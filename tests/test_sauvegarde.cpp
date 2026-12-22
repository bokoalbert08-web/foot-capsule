#include "Sauvegarde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

namespace {

    struct Tir {
        int32 numero;   // capsule dans l'équipe qui a le trait (0 à 4)
        int32 vx;
        int32 vy;
    };

    constexpr int32 kNbTirs = 12;
    const Tir kTirs[kNbTirs] = {
        {0, -256, -152}, {4, -90, 384}, {2, -165, -471}, {0, -358, 268},
        {1, 492, -358}, {4, -26, -72}, {2, -341, -297}, {0, -473, -329},
        {0, -166, 445}, {2, -485, 114}, {4, 224, 445}, {1, -231, -475}};
    constexpr int32 kPasMax = 900;

    // La même référence que tests/test_copies.cpp : l'état après les 12 tirs.
    constexpr uint64 kReference = 5766137111498823020ULL;

    void Preparer(Monde& m) {
        const int32 xs[5] = {120, 250, 250, 350, 350};
        const int32 ys[5] = {250, 130, 370, 200, 300};
        for (int32 i = 0; i < 5; ++i) m.AjouterCapsule(1 + i, 0, xs[i], ys[i]);
        for (int32 i = 0; i < 5; ++i) m.AjouterCapsule(6 + i, 1, 800 - xs[i], ys[i]);
        m.PlacerBallon(11, 400, 250);
        m.AjouterBut(12, 0, 0, 250);
        m.AjouterBut(13, 1, 800, 250);
    }

    bool MemeVec(const Vec2& a, const Vec2& b) {
        return a.x.raw == b.x.raw && a.y.raw == b.y.raw;
    }

    bool MemeObjet(const Objet& a, const Objet& b) {
        return a.id == b.id && MemeVec(a.pos, b.pos) && MemeVec(a.vit, b.vit) && MemeVec(a.depart, b.depart);
    }

    // Deux parties sont identiques si TOUS leurs champs le sont, pas seulement l'empreinte
    // (l'empreinte ne couvre ni les positions de départ, ni les buts, ni la durée du match).
    bool Egaux(const Monde& a, const Monde& b) {
        if (a.etape != b.etape || a.trait != b.trait || a.toursParEquipe != b.toursParEquipe) return false;
        if (a.toursJoues[0] != b.toursJoues[0] || a.toursJoues[1] != b.toursJoues[1]) return false;
        if (a.encaisseur != b.encaisseur || a.resultat != b.resultat) return false;
        if (a.score[0] != b.score[0] || a.score[1] != b.score[1]) return false;
        if (a.nbCapsules != b.nbCapsules || a.nbButs != b.nbButs) return false;
        if (!MemeObjet(a.ballon, b.ballon)) return false;
        for (int32 i = 0; i < a.nbCapsules; ++i) {
            if (!MemeObjet(a.capsules[i], b.capsules[i]) || a.capsules[i].equipe != b.capsules[i].equipe) return false;
        }
        for (int32 i = 0; i < a.nbButs; ++i) {
            if (a.buts[i].id != b.buts[i].id || a.buts[i].equipe != b.buts[i].equipe ||
                !MemeVec(a.buts[i].pos, b.buts[i].pos)) return false;
        }
        return a.Empreinte() == b.Empreinte();
    }

    // Joue un tir en entier sur une partie : pichenette, pas jusqu'à l'arrêt, fin du tour.
    void JouerTir(Monde& m, const Tir& t) {
        m.Pichenette(m.trait * 5 + t.numero, t.vx, t.vy);
        for (int32 k = 0; k < kPasMax; ++k) {
            m.Pas();
            m.ViderEvenements();
            if (m.TousArretes()) break;
        }
        m.FinDuTour();
    }

    // Termine un tir sur deux parties à la fois (a continue, b est la partie rechargée),
    // en comparant les empreintes après chaque pas. Renvoie vrai si elles sont toujours égales.
    bool TerminerTir(Monde& a, Monde& b) {
        bool identiques = (a.Empreinte() == b.Empreinte());
        for (int32 k = 0; k < kPasMax; ++k) {
            if (a.TousArretes() && b.TousArretes()) break;
            a.Pas();
            b.Pas();
            a.ViderEvenements();
            b.ViderEvenements();
            if (a.Empreinte() != b.Empreinte()) identiques = false;
        }
        a.FinDuTour();
        b.FinDuTour();
        if (a.Empreinte() != b.Empreinte()) identiques = false;
        return identiques;
    }

    // Change un entier du fichier PUIS recalcule la somme de contrôle : le fichier est
    // alors « valide » pour la somme, et c'est son contenu que le décodeur doit juger.
    void Retoucher(uint8* tampon, int32 decalage, int32 valeur) {
        EcrireI32LE(tampon + decalage, valeur);
        EcrireU32LE(tampon + DEC_SAUV_CONTROLE, SommeControle32(tampon, DEC_SAUV_CONTROLE));
    }

}

int TestSauvegarde() {
    echecs = 0;

    // 1. Aller-retour d'une partie neuve : 440 octets, en-tête FS, version 1, type 1.
    {
        Monde a;
        Preparer(a);
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
        const int32 ecrits = CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE);
        Verifier(ecrits == TAILLE_SAUVEGARDE_PARTIE);
        Verifier(tampon[0] == 0x46 && tampon[1] == 0x53 && tampon[2] == 1 && tampon[3] == 1);

        Monde b;
        Verifier(DecoderPartie(tampon, ecrits, b));
        Verifier(Egaux(a, b));
        Verifier(b.nbEvenements == 0);
    }

    // 2. Ordre des octets : petit-boutiste, vérifié octet par octet.
    {
        Monde a;
        Preparer(a);
        a.etape = 0x01020304;
        a.score[0] = 0x0A0B0C0D;
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
        Verifier(tampon[4] == 0x04 && tampon[5] == 0x03 && tampon[6] == 0x02 && tampon[7] == 0x01);
        Verifier(tampon[32] == 0x0D && tampon[33] == 0x0C && tampon[34] == 0x0B && tampon[35] == 0x0A);
    }

    // 3. Reprise après un nombre variable de tirs : la partie rechargée continue exactement
    //    comme l'originale, pas après pas, et finit sur la référence de MESURES.md.
    {
        const int32 apres[5] = {0, 3, 7, 8, 12};
        for (int32 s = 0; s < 5; ++s) {
            Monde a;
            Preparer(a);
            for (int32 i = 0; i < apres[s]; ++i) JouerTir(a, kTirs[i]);

            uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
            Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
            Monde b;
            Verifier(DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE, b));
            Verifier(Egaux(a, b));

            bool identiques = true;
            for (int32 i = apres[s]; i < kNbTirs; ++i) {
                a.Pichenette(a.trait * 5 + kTirs[i].numero, kTirs[i].vx, kTirs[i].vy);
                b.Pichenette(b.trait * 5 + kTirs[i].numero, kTirs[i].vx, kTirs[i].vy);
                if (!TerminerTir(a, b)) identiques = false;
            }
            Verifier(identiques);
            Verifier(Egaux(a, b));
            Verifier(a.Empreinte() == kReference);
            Verifier(b.Empreinte() == kReference);
        }
    }

    // 4. Sauvegarde en plein mouvement : les vitesses sont enregistrées.
    {
        Monde a;
        Preparer(a);
        a.Pichenette(a.trait * 5 + kTirs[0].numero, kTirs[0].vx, kTirs[0].vy);
        for (int32 k = 0; k < 40; ++k) {
            a.Pas();
            a.ViderEvenements();
        }
        Verifier(!a.TousArretes());
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
        Monde b;
        Verifier(DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE, b));
        Verifier(Egaux(a, b));
        Verifier(TerminerTir(a, b));
        Verifier(Egaux(a, b));
    }

    // 5. Sauvegarde juste après un but, avant la fin du tour : l'équipe qui a encaissé
    //    est enregistrée, et c'est bien elle qui rengage après le rechargement.
    {
        Monde a;
        Preparer(a);
        for (int32 i = 0; i < 7; ++i) JouerTir(a, kTirs[i]);
        a.Pichenette(a.trait * 5 + kTirs[7].numero, kTirs[7].vx, kTirs[7].vy);
        for (int32 k = 0; k < kPasMax && a.score[0] + a.score[1] == 0; ++k) {
            a.Pas();
            a.ViderEvenements();
        }
        Verifier(a.score[0] + a.score[1] == 1);
        Verifier(a.encaisseur >= 0);
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
        Monde b;
        Verifier(DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE, b));
        Verifier(Egaux(a, b));
        const int32 perdant = a.encaisseur;
        a.FinDuTour();
        b.FinDuTour();
        Verifier(a.trait == perdant && b.trait == perdant);
        Verifier(Egaux(a, b));
    }

    // 6. Un fichier abîmé est refusé : on change un seul bit de chaque octet, un par un.
    //    La partie de sortie ne doit pas être modifiée.
    {
        Monde a;
        Preparer(a);
        for (int32 i = 0; i < 5; ++i) JouerTir(a, kTirs[i]);
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);

        Monde temoin;
        Preparer(temoin);
        const uint64 avant = temoin.Empreinte();
        int32 refuses = 0;
        for (int32 i = 0; i < TAILLE_SAUVEGARDE_PARTIE; ++i) {
            uint8 copie[TAILLE_SAUVEGARDE_PARTIE] = {};
            for (int32 k = 0; k < TAILLE_SAUVEGARDE_PARTIE; ++k) copie[k] = tampon[k];
            copie[i] ^= 0x01;
            if (!DecoderPartie(copie, TAILLE_SAUVEGARDE_PARTIE, temoin)) ++refuses;
        }
        Verifier(refuses == TAILLE_SAUVEGARDE_PARTIE);
        Verifier(temoin.Empreinte() == avant);
    }

    // 7. Un fichier dont la somme de contrôle est juste mais dont le contenu est faux est refusé.
    {
        Monde a;
        Preparer(a);
        for (int32 i = 0; i < 5; ++i) JouerTir(a, kTirs[i]);
        uint8 base[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(a, base, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
        Monde temoin;
        Monde ok;
        Verifier(DecoderPartie(base, TAILLE_SAUVEGARDE_PARTIE, ok));   // le fichier de départ est bon

        uint8 f[TAILLE_SAUVEGARDE_PARTIE];
        auto copier = [&]() { for (int32 k = 0; k < TAILLE_SAUVEGARDE_PARTIE; ++k) f[k] = base[k]; };

        copier(); f[2] = 2;                               // version inconnue
        EcrireU32LE(f + DEC_SAUV_CONTROLE, SommeControle32(f, DEC_SAUV_CONTROLE));
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));

        copier(); f[3] = 2;                               // autre type (réglages)
        EcrireU32LE(f + DEC_SAUV_CONTROLE, SommeControle32(f, DEC_SAUV_CONTROLE));
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));

        copier(); Retoucher(f, 8, 5);                     // trait impossible
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, 28, 9);                    // résultat impossible
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, 40, 11);                   // trop de capsules
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, 44, 3);                    // trop de buts
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, 24, 3);                    // équipe qui a encaissé impossible
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, 20, 0);                    // durée du match impossible
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, DEC_SAUV_CAPSULES + 4, 2); // équipe d'une capsule impossible
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
        copier(); Retoucher(f, 32, a.score[0] + 1);       // score changé : l'empreinte ne correspond plus
        Verifier(!DecoderPartie(f, TAILLE_SAUVEGARDE_PARTIE, temoin));
    }

    // 8. Tailles et pointeurs invalides : refusés proprement.
    {
        Monde a;
        Preparer(a);
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE + 8] = {};
        Verifier(CoderPartie(a, nullptr, TAILLE_SAUVEGARDE_PARTIE) == 0);
        Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE - 1) == 0);
        Verifier(CoderPartie(a, tampon, TAILLE_SAUVEGARDE_PARTIE + 8) == TAILLE_SAUVEGARDE_PARTIE);
        Monde b;
        Verifier(!DecoderPartie(nullptr, TAILLE_SAUVEGARDE_PARTIE, b));
        Verifier(!DecoderPartie(tampon, 0, b));
        Verifier(!DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE - 1, b));
        Verifier(!DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE + 1, b));
        Verifier(DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE, b));
    }

    // 9. Une partie terminée et un monde vide se sauvegardent aussi.
    {
        Monde fin;
        Preparer(fin);
        fin.score[0] = 5;
        fin.resultat = Resultat::Victoire0;
        fin.toursJoues[0] = 7;
        fin.toursJoues[1] = 6;
        uint8 tampon[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(fin, tampon, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
        Monde relu;
        Verifier(DecoderPartie(tampon, TAILLE_SAUVEGARDE_PARTIE, relu));
        Verifier(Egaux(fin, relu));
        Verifier(relu.Terminee());

        Monde vide;
        uint8 t2[TAILLE_SAUVEGARDE_PARTIE] = {};
        Verifier(CoderPartie(vide, t2, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
        Monde relu2;
        Verifier(DecoderPartie(t2, TAILLE_SAUVEGARDE_PARTIE, relu2));
        Verifier(Egaux(vide, relu2));
    }

    return echecs;
}
