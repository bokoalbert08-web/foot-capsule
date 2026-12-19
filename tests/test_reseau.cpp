#include "../reseau/Message.h"
#include "Monde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

int TestReseau() {
    echecs = 0;

    // 1. Aller-retour d'une pichenette (valeurs positives et negatives).
    {
        MessagePichenette original;
        original.tour = 17;
        original.capsule = 4;
        original.vx = -625;
        original.vy = 750;

        uint8 tampon[TAILLE_MAX_MESSAGE] = {};
        const int32 ecrits = CoderPichenette(original, tampon, TAILLE_MAX_MESSAGE);
        Verifier(ecrits == TAILLE_MESSAGE_PICHENETTE);

        MessagePichenette relu;
        Verifier(DecoderPichenette(tampon, ecrits, relu));
        Verifier(relu == original);

        TypeMessage type = TypeMessage::Inconnu;
        Verifier(IdentifierMessage(tampon, ecrits, type));
        Verifier(type == TypeMessage::Pichenette);

        // Un message Pichenette ne doit pas etre accepte comme Empreinte.
        MessageEmpreinte mauvaisType;
        Verifier(!DecoderEmpreinte(tampon, ecrits, mauvaisType));
    }

    // 2. Valeurs extremes pour une pichenette (zero, min et max int32).
    {
        MessagePichenette extrem;
        extrem.tour = 0;
        extrem.capsule = 9;
        extrem.vx = -2147483647 - 1;
        extrem.vy = 2147483647;

        uint8 tampon[TAILLE_MAX_MESSAGE] = {};
        const int32 ecrits = CoderPichenette(extrem, tampon, TAILLE_MAX_MESSAGE);
        Verifier(ecrits == TAILLE_MESSAGE_PICHENETTE);

        MessagePichenette relu;
        Verifier(DecoderPichenette(tampon, ecrits, relu));
        Verifier(relu == extrem);
    }

    // 3. Ordre des octets fixe en petit-boutiste (verification octet par octet).
    {
        MessagePichenette msg;
        msg.tour = 0x01020304;
        msg.capsule = 0x05060708;
        msg.vx = -1;
        msg.vy = 0x11223344;

        uint8 tampon[TAILLE_MAX_MESSAGE] = {};
        const int32 ecrits = CoderPichenette(msg, tampon, TAILLE_MAX_MESSAGE);
        Verifier(ecrits == 24);

        // En-tete : 'F', 'M', version 1, type Pichenette (1).
        Verifier(tampon[0] == 0x46);
        Verifier(tampon[1] == 0x4D);
        Verifier(tampon[2] == 1);
        Verifier(tampon[3] == 1);

        // tour = 0x01020304 en petit-boutiste.
        Verifier(tampon[4] == 0x04 && tampon[5] == 0x03 && tampon[6] == 0x02 && tampon[7] == 0x01);
        // capsule = 0x05060708 en petit-boutiste.
        Verifier(tampon[8] == 0x08 && tampon[9] == 0x07 && tampon[10] == 0x06 && tampon[11] == 0x05);
        // vx = -1 -> quatre octets 0xFF en complement a deux.
        Verifier(tampon[12] == 0xFF && tampon[13] == 0xFF && tampon[14] == 0xFF && tampon[15] == 0xFF);
        // vy = 0x11223344 en petit-boutiste.
        Verifier(tampon[16] == 0x44 && tampon[17] == 0x33 && tampon[18] == 0x22 && tampon[19] == 0x11);
    }

    // 4. Alterer n'importe quel octet d'une pichenette (en-tete, donnees ou controle) fait echouer le decodage.
    {
        MessagePichenette original;
        original.tour = 3;
        original.capsule = 2;
        original.vx = 400;
        original.vy = -250;

        uint8 tampon[TAILLE_MAX_MESSAGE] = {};
        const int32 ecrits = CoderPichenette(original, tampon, TAILLE_MAX_MESSAGE);
        Verifier(ecrits == TAILLE_MESSAGE_PICHENETTE);

        for (int32 i = 0; i < ecrits; ++i) {
            uint8 copie[TAILLE_MAX_MESSAGE] = {};
            for (int32 k = 0; k < ecrits; ++k) copie[k] = tampon[k];
            copie[i] ^= 0x01;

            MessagePichenette temoin;
            temoin.tour = 999;
            temoin.capsule = 8;
            temoin.vx = 11;
            temoin.vy = 22;

            Verifier(!DecoderPichenette(copie, ecrits, temoin));
            // En cas d'echec, la structure de sortie ne doit pas avoir ete ecrasee.
            Verifier(temoin.tour == 999 && temoin.capsule == 8 && temoin.vx == 11 && temoin.vy == 22);

            TypeMessage type = TypeMessage::Inconnu;
            Verifier(!IdentifierMessage(copie, ecrits, type));
        }
    }

    // 5. Aller-retour d'un message d'empreinte 64 bits + verification petit-boutiste.
    {
        MessageEmpreinte original;
        original.tour = 0x0A0B0C0D;
        original.empreinte = 0x0102030405060708ULL;

        uint8 tampon[TAILLE_MAX_MESSAGE] = {};
        const int32 ecrits = CoderEmpreinte(original, tampon, TAILLE_MAX_MESSAGE);
        Verifier(ecrits == TAILLE_MESSAGE_EMPREINTE);

        Verifier(tampon[0] == 0x46 && tampon[1] == 0x4D && tampon[2] == 1 && tampon[3] == 2);
        Verifier(tampon[4] == 0x0D && tampon[5] == 0x0C && tampon[6] == 0x0B && tampon[7] == 0x0A);
        Verifier(tampon[8] == 0x08 && tampon[9] == 0x07 && tampon[10] == 0x06 && tampon[11] == 0x05);
        Verifier(tampon[12] == 0x04 && tampon[13] == 0x03 && tampon[14] == 0x02 && tampon[15] == 0x01);

        MessageEmpreinte relu;
        Verifier(DecoderEmpreinte(tampon, ecrits, relu));
        Verifier(relu == original);

        TypeMessage type = TypeMessage::Inconnu;
        Verifier(IdentifierMessage(tampon, ecrits, type));
        Verifier(type == TypeMessage::Empreinte);

        MessagePichenette mauvaisType;
        Verifier(!DecoderPichenette(tampon, ecrits, mauvaisType));

        // Alterer n'importe quel octet du message d'empreinte doit le faire refuser.
        for (int32 i = 0; i < ecrits; ++i) {
            uint8 copie[TAILLE_MAX_MESSAGE] = {};
            for (int32 k = 0; k < ecrits; ++k) copie[k] = tampon[k];
            copie[i] ^= 0x80;

            MessageEmpreinte temoin;
            temoin.tour = 55;
            temoin.empreinte = 123456ULL;
            Verifier(!DecoderEmpreinte(copie, ecrits, temoin));
            Verifier(temoin.tour == 55 && temoin.empreinte == 123456ULL);
        }
    }

    // 6. Integration avec une vraie empreinte calculee par Monde::Empreinte().
    {
        Monde m;
        m.AjouterCapsule(1, 0, 100, 250);
        m.PlacerBallon(2, 400, 250);
        m.Pichenette(0, 300, -120);
        for (int32 i = 0; i < 10; ++i) m.Pas();

        MessageEmpreinte env;
        env.tour = m.etape;
        env.empreinte = m.Empreinte();

        uint8 tampon[TAILLE_MAX_MESSAGE] = {};
        const int32 ecrits = CoderEmpreinte(env, tampon, TAILLE_MAX_MESSAGE);
        Verifier(ecrits == TAILLE_MESSAGE_EMPREINTE);

        MessageEmpreinte recu;
        Verifier(DecoderEmpreinte(tampon, ecrits, recu));
        Verifier(recu.tour == m.etape && recu.empreinte == m.Empreinte());
    }

    // 7. Tampons invalides, trop petits ou tronques : tous refuses proprement.
    {
        MessagePichenette p;
        MessageEmpreinte e;
        uint8 petit[10] = {};
        uint8 plein[TAILLE_MAX_MESSAGE] = {};

        Verifier(CoderPichenette(p, nullptr, TAILLE_MAX_MESSAGE) == 0);
        Verifier(CoderPichenette(p, petit, 10) == 0);
        Verifier(CoderPichenette(p, plein, TAILLE_MESSAGE_PICHENETTE - 1) == 0);

        Verifier(CoderEmpreinte(e, nullptr, TAILLE_MAX_MESSAGE) == 0);
        Verifier(CoderEmpreinte(e, petit, 10) == 0);
        Verifier(CoderEmpreinte(e, plein, TAILLE_MESSAGE_EMPREINTE - 1) == 0);

        const int32 np = CoderPichenette(p, plein, TAILLE_MAX_MESSAGE);
        Verifier(np == TAILLE_MESSAGE_PICHENETTE);
        Verifier(!DecoderPichenette(nullptr, np, p));
        Verifier(!DecoderPichenette(plein, 0, p));
        Verifier(!DecoderPichenette(plein, np - 1, p));
        Verifier(!DecoderPichenette(plein, np + 1, p));

        const int32 ne = CoderEmpreinte(e, plein, TAILLE_MAX_MESSAGE);
        Verifier(ne == TAILLE_MESSAGE_EMPREINTE);
        Verifier(!DecoderEmpreinte(nullptr, ne, e));
        Verifier(!DecoderEmpreinte(plein, 0, e));
        Verifier(!DecoderEmpreinte(plein, ne - 1, e));
        Verifier(!DecoderEmpreinte(plein, ne + 1, e));
    }

    return echecs;
}
