#include "MeilleursScores.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

static void RecalculerControleScores(uint8* tampon) {
    EcrireU32LE(tampon + DEC_SCORES_CONTROLE, SommeControle32(tampon, DEC_SCORES_CONTROLE));
}

int TestMeilleursScores() {
    echecs = 0;

    const int32 V0 = static_cast<int32>(Resultat::Victoire0);
    const int32 V1 = static_cast<int32>(Resultat::Victoire1);
    const int32 NUL = static_cast<int32>(Resultat::Nul);

    // 1. Liste vide : aller-retour et emplacements inutilises a zero.
    {
        MeilleursScores vide;
        uint8 tampon[TAILLE_SAUVEGARDE_SCORES] = {};
        const int32 n = CoderMeilleursScores(vide, tampon, TAILLE_SAUVEGARDE_SCORES);
        Verifier(n == 92);
        Verifier(tampon[0] == 0x46 && tampon[1] == 0x53); // 'F', 'S'
        Verifier(tampon[2] == 1);                          // version 1
        Verifier(tampon[3] == 3);                          // type MeilleursScores
        for (int32 i = DEC_SCORES_NB; i < DEC_SCORES_CONTROLE; ++i) {
            Verifier(tampon[i] == 0);
        }

        MeilleursScores relu;
        relu.Ajouter({5, 0, 10, V0});
        Verifier(DecoderMeilleursScores(tampon, n, relu));
        Verifier(relu.nb == 0);
        Verifier(relu == vide);
    }

    // 2. Insertions dans le desordre, tri par ecart puis buts puis tours, plafond a 5.
    {
        MeilleursScores s;
        Verifier(s.Ajouter({2, 1, 18, V0}));  // ecart 1, 2 buts, 18 tours
        Verifier(s.Ajouter({5, 1, 14, V1}));  // ecart 4, 5 buts, 14 tours
        Verifier(s.Ajouter({3, 3, 20, NUL})); // ecart 0, 3 buts, 20 tours
        Verifier(s.Ajouter({4, 2, 16, V0}));  // ecart 2, 4 buts, 16 tours
        Verifier(s.Ajouter({4, 2, 12, V1}));  // ecart 2, 4 buts, 12 tours (plus rapide)
        Verifier(s.nb == 5);
        Verifier(s.EstValideEtTrie());

        // Ordre attendu : (5-1, 14t), (4-2, 12t), (4-2, 16t), (2-1, 18t), (3-3, 20t)
        Verifier(s.entrees[0] == (EntreeScore{5, 1, 14, V1}));
        Verifier(s.entrees[1] == (EntreeScore{4, 2, 12, V1}));
        Verifier(s.entrees[2] == (EntreeScore{4, 2, 16, V0}));
        Verifier(s.entrees[3] == (EntreeScore{2, 1, 18, V0}));
        Verifier(s.entrees[4] == (EntreeScore{3, 3, 20, NUL}));

        // 6e entree plus faible que le 5e : refusee, liste inchangee.
        Verifier(!s.Ajouter({1, 1, 20, NUL}));
        Verifier(!s.Ajouter({3, 3, 20, NUL})); // egalite exacte avec le 5e : ne chasse pas l'ancien
        Verifier(s.nb == 5);
        Verifier(s.entrees[4] == (EntreeScore{3, 3, 20, NUL}));

        // Meme ecart que (2-1) mais plus de buts (3-2) : entre 4e et chasse (3-3).
        Verifier(s.Ajouter({3, 2, 20, V0}));
        Verifier(s.nb == 5);
        Verifier(s.entrees[3] == (EntreeScore{3, 2, 20, V0}));
        Verifier(s.entrees[4] == (EntreeScore{2, 1, 18, V0}));

        // Nouveau record absolu (5-0 en 8 tours) : passe premier, chasse (2-1).
        Verifier(s.Ajouter({5, 0, 8, V0}));
        Verifier(s.nb == 5);
        Verifier(s.entrees[0] == (EntreeScore{5, 0, 8, V0}));
        Verifier(s.entrees[4] == (EntreeScore{3, 2, 20, V0}));

        // Aller-retour complet sur les 5 entrees.
        uint8 tampon[TAILLE_SAUVEGARDE_SCORES] = {};
        const int32 n = CoderMeilleursScores(s, tampon, TAILLE_SAUVEGARDE_SCORES);
        Verifier(n == 92);

        MeilleursScores relu;
        Verifier(DecoderMeilleursScores(tampon, n, relu));
        Verifier(relu == s);
    }

    // 3. Extraction depuis un Monde (en cours refuse, victoire/nul acceptes).
    {
        Monde m;
        EntreeScore e;
        Verifier(!EntreeDepuisMonde(m, e)); // EnCours

        m.score[0] = 2;
        m.score[1] = 5;
        m.toursJoues[0] = 7;
        m.toursJoues[1] = 8;
        m.resultat = Resultat::Victoire1;
        Verifier(EntreeDepuisMonde(m, e));
        Verifier(e == (EntreeScore{5, 2, 15, V1}));

        m.score[0] = 3;
        m.score[1] = 3;
        m.toursJoues[0] = 10;
        m.toursJoues[1] = 10;
        m.resultat = Resultat::Nul;
        Verifier(EntreeDepuisMonde(m, e));
        Verifier(e == (EntreeScore{3, 3, 20, NUL}));
    }

    // 4. Entrees invalides refusees par Ajouter et CoderMeilleursScores.
    {
        MeilleursScores s;
        Verifier(!s.Ajouter({-1, 0, 5, V0}));   // buts negatifs
        Verifier(!s.Ajouter({3, -1, 5, V0}));   // buts adversaire negatifs
        Verifier(!s.Ajouter({3, 1, -2, V0}));   // tours negatifs
        Verifier(!s.Ajouter({3, 3, 10, V0}));   // victoire sans avantage de buts
        Verifier(!s.Ajouter({2, 4, 10, V1}));   // butsVainqueur < butsAdversaire
        Verifier(!s.Ajouter({3, 2, 10, NUL}));  // nul avec scores differents
        Verifier(!s.Ajouter({3, 1, 10, 0}));    // EnCours interdit
        Verifier(!s.Ajouter({3, 1, 10, 99}));   // resultat inconnu
        Verifier(s.nb == 0);

        // Liste non triee construite a la main : refusee au codage.
        MeilleursScores malTriee;
        malTriee.nb = 2;
        malTriee.entrees[0] = {2, 1, 18, V0};
        malTriee.entrees[1] = {5, 0, 10, V1};
        uint8 tampon[TAILLE_SAUVEGARDE_SCORES] = {};
        Verifier(CoderMeilleursScores(malTriee, tampon, 92) == 0);
    }

    // 5. Alterer n'importe quel octet (0 a 91) fait refuser le decodage sans ecraser la sortie.
    {
        MeilleursScores s;
        Verifier(s.Ajouter({5, 1, 12, V0}));
        Verifier(s.Ajouter({3, 2, 19, V1}));

        uint8 tampon[TAILLE_SAUVEGARDE_SCORES] = {};
        const int32 n = CoderMeilleursScores(s, tampon, TAILLE_SAUVEGARDE_SCORES);
        Verifier(n == 92);

        // Verifie que les 3 emplacements inutilises (indices 2..4) sont bien a zero.
        for (int32 i = DEC_SCORES_ENTREES + 2 * TAILLE_ENTREE_SCORE; i < DEC_SCORES_CONTROLE; ++i) {
            Verifier(tampon[i] == 0);
        }

        for (int32 i = 0; i < n; ++i) {
            uint8 copie[TAILLE_SAUVEGARDE_SCORES] = {};
            for (int32 k = 0; k < n; ++k) copie[k] = tampon[k];
            copie[i] ^= 0x01;

            MeilleursScores temoin;
            temoin.Ajouter({4, 0, 9, V0});
            Verifier(!DecoderMeilleursScores(copie, n, temoin));
            Verifier(temoin.nb == 1 && temoin.entrees[0] == (EntreeScore{4, 0, 9, V0}));
        }
    }

    // 6. Version inconnue, mauvais type, nb hors limites, entree invalide ou liste non triee
    //    refuses meme avec une somme de controle recalculee.
    {
        MeilleursScores s;
        Verifier(s.Ajouter({5, 1, 12, V0}));
        Verifier(s.Ajouter({2, 1, 18, V1}));
        uint8 base[TAILLE_SAUVEGARDE_SCORES] = {};
        Verifier(CoderMeilleursScores(s, base, 92) == 92);

        MeilleursScores out;

        // Mauvaise version
        uint8 badVer[92] = {};
        for (int32 k = 0; k < 92; ++k) badVer[k] = base[k];
        badVer[2] = 2;
        RecalculerControleScores(badVer);
        Verifier(!DecoderMeilleursScores(badVer, 92, out));

        // Mauvais type
        uint8 badType[92] = {};
        for (int32 k = 0; k < 92; ++k) badType[k] = base[k];
        badType[3] = static_cast<uint8>(TypeSauvegarde::Reglages);
        RecalculerControleScores(badType);
        Verifier(!DecoderMeilleursScores(badType, 92, out));

        // nb = 6 (> 5)
        uint8 badNbHaut[92] = {};
        for (int32 k = 0; k < 92; ++k) badNbHaut[k] = base[k];
        EcrireI32LE(badNbHaut + DEC_SCORES_NB, 6);
        RecalculerControleScores(badNbHaut);
        Verifier(!DecoderMeilleursScores(badNbHaut, 92, out));

        // nb = -1
        uint8 badNbBas[92] = {};
        for (int32 k = 0; k < 92; ++k) badNbBas[k] = base[k];
        EcrireI32LE(badNbBas + DEC_SCORES_NB, -1);
        RecalculerControleScores(badNbBas);
        Verifier(!DecoderMeilleursScores(badNbBas, 92, out));

        // Ordre inverse dans le tampon (entree 0 moins bonne que entree 1)
        uint8 nonTrie[92] = {};
        for (int32 k = 0; k < 92; ++k) nonTrie[k] = base[k];
        for (int32 b = 0; b < TAILLE_ENTREE_SCORE; ++b) {
            nonTrie[DEC_SCORES_ENTREES + b] = base[DEC_SCORES_ENTREES + TAILLE_ENTREE_SCORE + b];
            nonTrie[DEC_SCORES_ENTREES + TAILLE_ENTREE_SCORE + b] = base[DEC_SCORES_ENTREES + b];
        }
        RecalculerControleScores(nonTrie);
        Verifier(!DecoderMeilleursScores(nonTrie, 92, out));

        // Entree corrompue (resultat = EnCours = 0)
        uint8 badRes[92] = {};
        for (int32 k = 0; k < 92; ++k) badRes[k] = base[k];
        EcrireI32LE(badRes + DEC_SCORES_ENTREES + 12, 0);
        RecalculerControleScores(badRes);
        Verifier(!DecoderMeilleursScores(badRes, 92, out));
    }

    // 7. Tampons invalides ou mauvaises tailles refuses proprement.
    {
        MeilleursScores s;
        s.Ajouter({4, 1, 11, V0});
        uint8 tampon[TAILLE_SAUVEGARDE_SCORES] = {};
        Verifier(CoderMeilleursScores(s, nullptr, 92) == 0);
        Verifier(CoderMeilleursScores(s, tampon, 91) == 0);
        Verifier(CoderMeilleursScores(s, tampon, 92) == 92);

        MeilleursScores out;
        Verifier(!DecoderMeilleursScores(nullptr, 92, out));
        Verifier(!DecoderMeilleursScores(tampon, 0, out));
        Verifier(!DecoderMeilleursScores(tampon, 91, out));
        Verifier(!DecoderMeilleursScores(tampon, 93, out));
    }

    return echecs;
}
