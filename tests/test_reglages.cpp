#include "Reglages.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

static void RecalculerControle(uint8* tampon) {
    EcrireU32LE(tampon + DEC_REG_CONTROLE, SommeControle32(tampon, DEC_REG_CONTROLE));
}

int TestReglages() {
    echecs = 0;

    // 1. Aller-retour avec valeurs par defaut, bornes et cas intermediaire.
    {
        const Reglages cas[4] = {
            {100, false},
            {0, true},
            {37, true},
            {64, false},
        };
        for (int32 i = 0; i < 4; ++i) {
            uint8 tampon[TAILLE_SAUVEGARDE_REGLAGES] = {};
            const int32 n = CoderReglages(cas[i], tampon, TAILLE_SAUVEGARDE_REGLAGES);
            Verifier(n == TAILLE_SAUVEGARDE_REGLAGES);

            Reglages relu;
            relu.volume = 50;
            relu.sonCoupe = !cas[i].sonCoupe;
            Verifier(DecoderReglages(tampon, n, relu));
            Verifier(relu == cas[i]);
        }
    }

    // 2. Verification octet par octet de l'en-tete commun "FS", version 1, type 2 et petit-boutiste.
    {
        Reglages r;
        r.volume = 75; // 0x4B
        r.sonCoupe = true;

        uint8 tampon[TAILLE_SAUVEGARDE_REGLAGES] = {};
        const int32 n = CoderReglages(r, tampon, TAILLE_SAUVEGARDE_REGLAGES);
        Verifier(n == 16);
        Verifier(tampon[0] == 0x46 && tampon[1] == 0x53); // 'F', 'S'
        Verifier(tampon[2] == 1);                          // version 1
        Verifier(tampon[3] == 2);                          // type Reglages
        Verifier(tampon[4] == 75 && tampon[5] == 0 && tampon[6] == 0 && tampon[7] == 0);
        Verifier(tampon[8] == 1 && tampon[9] == 0 && tampon[10] == 0 && tampon[11] == 0);
    }

    // 3. Alterer n'importe quel octet (0 a 15) fait refuser le decodage sans ecraser la sortie.
    {
        Reglages original;
        original.volume = 80;
        original.sonCoupe = false;

        uint8 tampon[TAILLE_SAUVEGARDE_REGLAGES] = {};
        const int32 n = CoderReglages(original, tampon, TAILLE_SAUVEGARDE_REGLAGES);
        Verifier(n == TAILLE_SAUVEGARDE_REGLAGES);

        for (int32 i = 0; i < n; ++i) {
            uint8 copie[TAILLE_SAUVEGARDE_REGLAGES] = {};
            for (int32 k = 0; k < n; ++k) copie[k] = tampon[k];
            copie[i] ^= 0x01;

            Reglages temoin;
            temoin.volume = 42;
            temoin.sonCoupe = true;
            Verifier(!DecoderReglages(copie, n, temoin));
            Verifier(temoin.volume == 42 && temoin.sonCoupe);
        }
    }

    // 4. Version inconnue et mauvais type refuses meme avec une somme de controle valide.
    {
        Reglages r;
        r.volume = 50;
        r.sonCoupe = false;
        uint8 tampon[TAILLE_SAUVEGARDE_REGLAGES] = {};
        Verifier(CoderReglages(r, tampon, TAILLE_SAUVEGARDE_REGLAGES) == 16);

        uint8 mauvaiseVersion[TAILLE_SAUVEGARDE_REGLAGES] = {};
        for (int32 k = 0; k < 16; ++k) mauvaiseVersion[k] = tampon[k];
        mauvaiseVersion[2] = 2;
        RecalculerControle(mauvaiseVersion);
        Reglages out;
        Verifier(!DecoderReglages(mauvaiseVersion, 16, out));

        uint8 mauvaisType[TAILLE_SAUVEGARDE_REGLAGES] = {};
        for (int32 k = 0; k < 16; ++k) mauvaisType[k] = tampon[k];
        mauvaisType[3] = static_cast<uint8>(TypeSauvegarde::Partie);
        RecalculerControle(mauvaisType);
        Verifier(!DecoderReglages(mauvaisType, 16, out));
    }

    // 5. Valeurs hors limites refusees (au codage comme au decodage avec somme valide).
    {
        uint8 tampon[TAILLE_SAUVEGARDE_REGLAGES] = {};
        Reglages tropBas{-1, false};
        Reglages tropHaut{101, false};
        Verifier(CoderReglages(tropBas, tampon, 16) == 0);
        Verifier(CoderReglages(tropHaut, tampon, 16) == 0);

        Reglages bon{50, false};
        Verifier(CoderReglages(bon, tampon, 16) == 16);

        uint8 badVol[TAILLE_SAUVEGARDE_REGLAGES] = {};
        for (int32 k = 0; k < 16; ++k) badVol[k] = tampon[k];
        EcrireI32LE(badVol + DEC_REG_VOLUME, 101);
        RecalculerControle(badVol);
        Reglages out;
        Verifier(!DecoderReglages(badVol, 16, out));

        uint8 badVolNeg[TAILLE_SAUVEGARDE_REGLAGES] = {};
        for (int32 k = 0; k < 16; ++k) badVolNeg[k] = tampon[k];
        EcrireI32LE(badVolNeg + DEC_REG_VOLUME, -5);
        RecalculerControle(badVolNeg);
        Verifier(!DecoderReglages(badVolNeg, 16, out));

        uint8 badCoupe[TAILLE_SAUVEGARDE_REGLAGES] = {};
        for (int32 k = 0; k < 16; ++k) badCoupe[k] = tampon[k];
        EcrireI32LE(badCoupe + DEC_REG_SON_COUPE, 2);
        RecalculerControle(badCoupe);
        Verifier(!DecoderReglages(badCoupe, 16, out));
    }

    // 6. Tampons invalides ou mauvaises tailles refuses proprement.
    {
        Reglages r{70, false};
        uint8 tampon[TAILLE_SAUVEGARDE_REGLAGES] = {};
        Verifier(CoderReglages(r, nullptr, 16) == 0);
        Verifier(CoderReglages(r, tampon, 15) == 0);
        Verifier(CoderReglages(r, tampon, 16) == 16);

        Reglages out;
        Verifier(!DecoderReglages(nullptr, 16, out));
        Verifier(!DecoderReglages(tampon, 0, out));
        Verifier(!DecoderReglages(tampon, 15, out));
        Verifier(!DecoderReglages(tampon, 17, out));
    }

    return echecs;
}
