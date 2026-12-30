#pragma once

// Liste des 5 meilleurs scores de Foot Mboa, triee, codee et decodee en octets
// (FORMAT.md, type 3). Ne touche ni au disque ni a un fil : c'est ecran/ qui ecrit
// le fichier. Aucun float, aucune bibliotheque standard.

#include "NKCore/NkTypes.h"
#include "Sauvegarde.h"
#include "../reseau/Message.h"

namespace foot {

    using namespace nkentseu;

    constexpr int32 MAX_MEILLEURS_SCORES = 5;
    constexpr int32 TAILLE_ENTREE_SCORE = 16;          // 4 int32
    constexpr int32 TAILLE_SAUVEGARDE_SCORES = 92;     // 4 en-tete + 4 nb + 5*16 + 4 controle
    constexpr int32 DEC_SCORES_NB = 4;
    constexpr int32 DEC_SCORES_ENTREES = 8;
    constexpr int32 DEC_SCORES_CONTROLE = 88;

    // Resultat d'une partie terminee (meme codage de `resultat` que Resultat dans Monde.h :
    // 1 = victoire equipe 0, 2 = victoire equipe 1, 3 = match nul).
    struct EntreeScore {
        int32 butsVainqueur = 0;
        int32 butsAdversaire = 0;
        int32 tours = 0;
        int32 resultat = static_cast<int32>(Resultat::Victoire0);

        bool operator==(const EntreeScore& b) const {
            return butsVainqueur == b.butsVainqueur
                && butsAdversaire == b.butsAdversaire
                && tours == b.tours
                && resultat == b.resultat;
        }
        bool operator!=(const EntreeScore& b) const { return !(*this == b); }
    };

    inline bool EstEntreeScoreValide(const EntreeScore& e) {
        if (e.butsVainqueur < 0 || e.butsAdversaire < 0 || e.tours < 0) return false;
        if (e.resultat == static_cast<int32>(Resultat::Victoire0)
            || e.resultat == static_cast<int32>(Resultat::Victoire1)) {
            return e.butsVainqueur > e.butsAdversaire;
        }
        if (e.resultat == static_cast<int32>(Resultat::Nul)) {
            return e.butsVainqueur == e.butsAdversaire;
        }
        return false;
    }

    // Construit une EntreeScore a partir d'un Monde termine. Renvoie false si la partie est en cours.
    inline bool EntreeDepuisMonde(const Monde& m, EntreeScore& sortie) {
        if (m.resultat == Resultat::EnCours) return false;
        const int32 s0 = m.score[0];
        const int32 s1 = m.score[1];
        EntreeScore e;
        if (m.resultat == Resultat::Victoire0) {
            e.butsVainqueur = s0;
            e.butsAdversaire = s1;
        } else if (m.resultat == Resultat::Victoire1) {
            e.butsVainqueur = s1;
            e.butsAdversaire = s0;
        } else {
            e.butsVainqueur = s0;
            e.butsAdversaire = s1;
        }
        e.tours = m.toursJoues[0] + m.toursJoues[1];
        e.resultat = static_cast<int32>(m.resultat);
        if (!EstEntreeScoreValide(e)) return false;
        sortie = e;
        return true;
    }

    // Renvoie vrai si `a` se classe strictement devant `b` :
    // 1) plus grand ecart de buts, 2) plus de buts marques, 3) moins de tours joues.
    inline bool EstMeilleurScore(const EntreeScore& a, const EntreeScore& b) {
        const int64 ecartA = static_cast<int64>(a.butsVainqueur) - static_cast<int64>(a.butsAdversaire);
        const int64 ecartB = static_cast<int64>(b.butsVainqueur) - static_cast<int64>(b.butsAdversaire);
        if (ecartA != ecartB) return ecartA > ecartB;
        if (a.butsVainqueur != b.butsVainqueur) return a.butsVainqueur > b.butsVainqueur;
        if (a.tours != b.tours) return a.tours < b.tours;
        return false;
    }

    struct MeilleursScores {
        EntreeScore entrees[MAX_MEILLEURS_SCORES];
        int32 nb = 0;

        // Insere `e` a sa place triee si elle entre dans le top 5.
        // Renvoie vrai si l'entree a ete retenue, faux si elle est invalide ou hors du top 5.
        bool Ajouter(const EntreeScore& e) {
            if (!EstEntreeScoreValide(e)) return false;
            if (nb < 0 || nb > MAX_MEILLEURS_SCORES) return false;

            int32 pos = 0;
            while (pos < nb && !EstMeilleurScore(e, entrees[pos])) {
                ++pos;
            }
            if (pos >= MAX_MEILLEURS_SCORES) return false;

            const int32 nouveauNb = (nb < MAX_MEILLEURS_SCORES) ? (nb + 1) : MAX_MEILLEURS_SCORES;
            for (int32 i = nouveauNb - 1; i > pos; --i) {
                entrees[i] = entrees[i - 1];
            }
            entrees[pos] = e;
            nb = nouveauNb;
            return true;
        }

        bool EstValideEtTrie() const {
            if (nb < 0 || nb > MAX_MEILLEURS_SCORES) return false;
            for (int32 i = 0; i < nb; ++i) {
                if (!EstEntreeScoreValide(entrees[i])) return false;
                if (i > 0 && EstMeilleurScore(entrees[i], entrees[i - 1])) return false;
            }
            return true;
        }

        bool operator==(const MeilleursScores& b) const {
            if (nb != b.nb) return false;
            for (int32 i = 0; i < nb; ++i) {
                if (entrees[i] != b.entrees[i]) return false;
            }
            return true;
        }
        bool operator!=(const MeilleursScores& b) const { return !(*this == b); }
    };

    // Code la liste des meilleurs scores sur 92 octets. Renvoie 92 en cas de succes, 0 sinon.
    inline int32 CoderMeilleursScores(const MeilleursScores& s, uint8* tampon, int32 capacite) {
        if (tampon == nullptr || capacite < TAILLE_SAUVEGARDE_SCORES) return 0;
        if (!s.EstValideEtTrie()) return 0;

        for (int32 i = 0; i < TAILLE_SAUVEGARDE_SCORES; ++i) tampon[i] = 0;

        tampon[0] = MAGIE_SAUVEGARDE_0;
        tampon[1] = MAGIE_SAUVEGARDE_1;
        tampon[2] = VERSION_SAUVEGARDE;
        tampon[3] = static_cast<uint8>(TypeSauvegarde::MeilleursScores);

        EcrivainSauvegarde w{tampon, DEC_SCORES_NB};
        w.Entier(s.nb);
        for (int32 i = 0; i < s.nb; ++i) {
            w.pos = DEC_SCORES_ENTREES + TAILLE_ENTREE_SCORE * i;
            w.Entier(s.entrees[i].butsVainqueur);
            w.Entier(s.entrees[i].butsAdversaire);
            w.Entier(s.entrees[i].tours);
            w.Entier(s.entrees[i].resultat);
        }

        EcrireU32LE(tampon + DEC_SCORES_CONTROLE, SommeControle32(tampon, DEC_SCORES_CONTROLE));
        return TAILLE_SAUVEGARDE_SCORES;
    }

    // Decode une liste de meilleurs scores. Ne modifie pas `sortie` si le tampon est refuse.
    inline bool DecoderMeilleursScores(const uint8* tampon, int32 taille, MeilleursScores& sortie) {
        if (tampon == nullptr || taille != TAILLE_SAUVEGARDE_SCORES) return false;
        if (tampon[0] != MAGIE_SAUVEGARDE_0 || tampon[1] != MAGIE_SAUVEGARDE_1) return false;
        if (tampon[2] != VERSION_SAUVEGARDE) return false;
        if (tampon[3] != static_cast<uint8>(TypeSauvegarde::MeilleursScores)) return false;
        if (SommeControle32(tampon, DEC_SCORES_CONTROLE) != LireU32LE(tampon + DEC_SCORES_CONTROLE)) {
            return false;
        }

        MeilleursScores tmp;
        LecteurSauvegarde r{tampon, DEC_SCORES_NB};
        tmp.nb = r.Entier();
        if (tmp.nb < 0 || tmp.nb > MAX_MEILLEURS_SCORES) return false;

        for (int32 i = 0; i < tmp.nb; ++i) {
            r.pos = DEC_SCORES_ENTREES + TAILLE_ENTREE_SCORE * i;
            tmp.entrees[i].butsVainqueur = r.Entier();
            tmp.entrees[i].butsAdversaire = r.Entier();
            tmp.entrees[i].tours = r.Entier();
            tmp.entrees[i].resultat = r.Entier();
        }

        if (!tmp.EstValideEtTrie()) return false;

        sortie = tmp;
        return true;
    }

}
