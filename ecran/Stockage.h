#pragma once

// Le stockage de la partie sur le disque (décision 7, FORMAT.md). C'est l'écran qui touche
// aux fichiers ; regles/Sauvegarde.h, lui, ne fait que transformer la partie en octets.
//
// Trois fichiers dans le dossier de données de l'utilisateur (sous-dossier FootMboa) :
//   partie.tmp : la sauvegarde en cours d'écriture
//   partie.sav : la dernière sauvegarde complète
//   partie.bak : l'avant-dernière, gardée comme secours

#include "NKCore/NkTypes.h"
#include "NKThreading/NkMutex.h"
#include "NKThreading/NkThread.h"
#include "Sauvegarde.h"

namespace foot {

    // Enregistre la partie, dans le fil appelant. Renvoie vrai si la nouvelle sauvegarde est en place.
    bool EcrirePartie(const Monde& m);

    // Cherche une sauvegarde valide (le fichier temporaire, puis la sauvegarde, puis la copie
    // de secours) et la met dans `sortie`. Renvoie faux s'il n'y en a aucune ; `sortie` n'est
    // alors pas modifiée.
    bool LirePartie(Monde& sortie);

    // Supprime les fichiers de sauvegarde (par exemple quand la partie est terminée).
    void EffacerPartie();

    // L'écriture de la sauvegarde dans un fil de travail (NKThreading). Le fil du jeu code la
    // partie en octets (instantané), puis un fil écrit ces octets sur le disque : un disque lent
    // ne bloque donc jamais l'image. Il n'y a qu'une écriture à la fois.
    class EcritureAsynchrone {
    public:
        EcritureAsynchrone() = default;
        EcritureAsynchrone(const EcritureAsynchrone&) = delete;
        EcritureAsynchrone& operator=(const EcritureAsynchrone&) = delete;
        ~EcritureAsynchrone();   // attend la fin de l'écriture en cours

        // Lance l'écriture. Renvoie vrai si elle est partie. Renvoie faux si l'écriture précédente
        // n'est pas terminée (cette sauvegarde est sautée : la prochaine fin de tour réessaiera)
        // ou si le fil n'a pas pu démarrer.
        bool Lancer(const Monde& m);

        // Attend la fin de l'écriture en cours (fermeture du jeu, effacement de la sauvegarde).
        void Attendre();

        // Résultat de la dernière écriture terminée : 1 réussie, -1 échouée, 0 rien de nouveau.
        // Le résultat est remis à 0 une fois lu.
        int32 ResultatPrecedent();

    private:
        nkentseu::threading::NkThread mFil;
        nkentseu::threading::NkMutex mVerrou;   // protège mOccupe et mResultat
        uint8 mOctets[TAILLE_SAUVEGARDE_PARTIE] = {};
        bool mOccupe = false;
        int32 mResultat = 0;
    };

}
