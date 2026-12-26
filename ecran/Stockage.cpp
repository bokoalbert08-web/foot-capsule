#include "Stockage.h"

#include "NKFileSystem/NkDirectory.h"
#include "NKFileSystem/NkFile.h"
#include "NKFileSystem/NkPath.h"
#include "NKThreading/NkScopedLock.h"

namespace foot {

    namespace {

        // Le dossier de la sauvegarde : <données de l'utilisateur>/FootMboa. On n'écrit pas à côté
        // de l'exécutable : une fois le jeu livré dans un zip, ce dossier peut être en lecture seule.
        NkPath DossierSauvegarde() {
            NkPath dossier = NkDirectory::GetAppDataDirectory();
            dossier.Append("FootMboa");
            return dossier;
        }

        NkPath NomFichier(const char* nom) {
            NkPath chemin = DossierSauvegarde();
            chemin.Append(nom);
            return chemin;
        }

        // Lit un fichier de sauvegarde et le décode. `sortie` n'est modifiée que si tout est bon.
        bool LireFichier(const NkPath& chemin, Monde& sortie) {
            if (!NkFile::Exists(chemin)) return false;
            NkFile fichier(chemin, NkFileMode::NK_READ_BINARY);
            if (!fichier.IsOpen()) return false;
            uint8 octets[TAILLE_SAUVEGARDE_PARTIE + 8];
            const usize lus = fichier.Read(octets, sizeof(octets));
            fichier.Close();
            return DecoderPartie(octets, static_cast<int32>(lus), sortie);
        }

        // Écrit 440 octets de sauvegarde sur le disque, avec le protocole de la décision 7.
        bool EcrireOctets(const uint8* octets) {
            const NkPath dossier = DossierSauvegarde();
            if (!NkDirectory::Exists(dossier)) NkDirectory::CreateRecursive(dossier);
            const NkPath tmp = NomFichier("partie.tmp");
            const NkPath sav = NomFichier("partie.sav");
            const NkPath bak = NomFichier("partie.bak");

            // 1. La nouvelle sauvegarde est d'abord écrite dans le fichier temporaire. Si le jeu est
            //    arrêté ici, le fichier temporaire est incomplet : il sera refusé (somme de contrôle),
            //    et l'ancienne sauvegarde n'a pas été touchée.
            {
                NkFile fichier(tmp, NkFileMode::NK_WRITE_BINARY);
                if (!fichier.IsOpen()) return false;
                const usize ecrits = fichier.Write(octets, static_cast<usize>(TAILLE_SAUVEGARDE_PARTIE));
                fichier.Flush();
                fichier.Close();
                if (ecrits != static_cast<usize>(TAILLE_SAUVEGARDE_PARTIE)) return false;
            }

            // 2. L'ancienne sauvegarde devient la copie de secours. On supprime d'abord l'ancienne
            //    copie de secours : le moteur ne dit pas si un déplacement écrase un fichier existant.
            if (NkFile::Exists(sav)) {
                if (NkFile::Exists(bak)) NkFile::Delete(bak);
                if (!NkFile::Move(sav, bak)) return false;
            }

            // 3. La nouvelle sauvegarde prend la place. Entre les étapes 2 et 3, il n'y a plus de
            //    partie.sav, mais le fichier temporaire est complet : LirePartie le trouve d'abord.
            return NkFile::Move(tmp, sav);
        }

    }

    bool EcrirePartie(const Monde& m) {
        uint8 octets[TAILLE_SAUVEGARDE_PARTIE];
        if (CoderPartie(m, octets, TAILLE_SAUVEGARDE_PARTIE) != TAILLE_SAUVEGARDE_PARTIE) return false;
        return EcrireOctets(octets);
    }

    bool LirePartie(Monde& sortie) {
        // Ordre : le fichier temporaire (complet si l'arrêt a eu lieu entre deux étapes, refusé
        // s'il est incomplet), puis la sauvegarde, puis la copie de secours.
        if (LireFichier(NomFichier("partie.tmp"), sortie)) return true;
        if (LireFichier(NomFichier("partie.sav"), sortie)) return true;
        return LireFichier(NomFichier("partie.bak"), sortie);
    }

    void EffacerPartie() {
        const char* noms[3] = {"partie.tmp", "partie.sav", "partie.bak"};
        for (int32 i = 0; i < 3; ++i) {
            const NkPath chemin = NomFichier(noms[i]);
            if (NkFile::Exists(chemin)) NkFile::Delete(chemin);
        }
    }

    // --- L'écriture dans un fil de travail ---

    EcritureAsynchrone::~EcritureAsynchrone() {
        Attendre();
    }

    bool EcritureAsynchrone::Lancer(const Monde& m) {
        // Le codage en octets est instantané : on le fait dans le fil du jeu, sur une copie
        // de la partie à l'instant T. Le fil de travail n'a jamais accès à la partie en cours.
        uint8 octets[TAILLE_SAUVEGARDE_PARTIE];
        if (CoderPartie(m, octets, TAILLE_SAUVEGARDE_PARTIE) != TAILLE_SAUVEGARDE_PARTIE) return false;

        {
            nkentseu::threading::NkScopedLock<nkentseu::threading::NkMutex> verrou(mVerrou);
            if (mOccupe) return false;   // l'écriture précédente n'est pas finie : on saute celle-ci
            mOccupe = true;
        }
        // L'écriture précédente a signalé qu'elle est finie : récupérer son fil est immédiat.
        if (mFil.Joinable()) mFil.Join();

        for (int32 i = 0; i < TAILLE_SAUVEGARDE_PARTIE; ++i) mOctets[i] = octets[i];
        mFil = nkentseu::threading::NkThread([this](void*) {
            const bool reussi = EcrireOctets(mOctets);
            nkentseu::threading::NkScopedLock<nkentseu::threading::NkMutex> verrou(mVerrou);
            mResultat = reussi ? 1 : -1;
            mOccupe = false;
        });

        if (!mFil.Joinable()) {   // le fil n'a pas pu démarrer : on ne reste pas bloqué sur « occupé »
            nkentseu::threading::NkScopedLock<nkentseu::threading::NkMutex> verrou(mVerrou);
            mOccupe = false;
            mResultat = -1;
            return false;
        }
        return true;
    }

    void EcritureAsynchrone::Attendre() {
        if (mFil.Joinable()) mFil.Join();
    }

    int32 EcritureAsynchrone::ResultatPrecedent() {
        nkentseu::threading::NkScopedLock<nkentseu::threading::NkMutex> verrou(mVerrou);
        const int32 r = mResultat;
        mResultat = 0;
        return r;
    }

}
