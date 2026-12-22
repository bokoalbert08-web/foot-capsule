#include "Monde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

namespace {

    // Un tir du scénario : le numéro de la capsule dans l'équipe qui a le trait (0 à 4),
    // puis la vitesse de la pichenette en unités par seconde (jamais plus de 750).
    struct Tir {
        int32 numero;
        int32 vx;
        int32 vy;
    };

    constexpr int32 kNbTirs = 12;
    const Tir kTirs[kNbTirs] = {
        {0, -256, -152}, {4, -90, 384}, {2, -165, -471}, {0, -358, 268},
        {1, 492, -358}, {4, -26, -72}, {2, -341, -297}, {0, -473, -329},
        {0, -166, 445}, {2, -485, 114}, {4, 224, 445}, {1, -231, -475}};

    // Le temps d'un tir : au plus 900 pas (15 secondes) pour que tout s'arrête.
    constexpr int32 kPasMax = 900;

    // L'empreinte de référence gardée dans MESURES.md : l'état après les 12 tirs.
    constexpr uint64 kReference = 5766137111498823020ULL;

    // Même position de départ que le jeu : 5 capsules par équipe, un ballon, deux buts.
    void Preparer(Monde& m) {
        const int32 xs[5] = {120, 250, 250, 350, 350};
        const int32 ys[5] = {250, 130, 370, 200, 300};
        for (int32 i = 0; i < 5; ++i) m.AjouterCapsule(1 + i, 0, xs[i], ys[i]);
        for (int32 i = 0; i < 5; ++i) m.AjouterCapsule(6 + i, 1, 800 - xs[i], ys[i]);
        m.PlacerBallon(11, 400, 250);
        m.AjouterBut(12, 0, 0, 250);
        m.AjouterBut(13, 1, 800, 250);
    }

    // Joue un tir sur deux copies avec exactement les mêmes entrées, comme le fait le jeu :
    // pichenette, pas jusqu'à l'arrêt de tout, puis fin du tour. Compare les empreintes
    // avant le tir, après chaque pas et après la fin du tour. Renvoie vrai si elles
    // ont toujours été égales. `evenements` (facultatif) compte les événements de la copie a.
    bool Parallele(Monde& a, Monde& b, const Tir& t, int32* evenements) {
        a.Pichenette(a.trait * 5 + t.numero, t.vx, t.vy);
        b.Pichenette(b.trait * 5 + t.numero, t.vx, t.vy);
        bool identiques = (a.Empreinte() == b.Empreinte());
        for (int32 k = 0; k < kPasMax; ++k) {
            a.Pas();
            b.Pas();
            if (evenements != nullptr) {
                for (int32 j = 0; j < a.nbEvenements; ++j) ++evenements[static_cast<int32>(a.evenements[j].type)];
            }
            a.ViderEvenements();
            b.ViderEvenements();
            if (a.Empreinte() != b.Empreinte()) identiques = false;
            if (a.TousArretes() && b.TousArretes()) break;
        }
        a.FinDuTour();
        b.FinDuTour();
        if (a.Empreinte() != b.Empreinte()) identiques = false;
        return identiques;
    }

}

int TestCopies() {
    echecs = 0;

    // 1. Deux copies construites séparément, mêmes entrées : même empreinte à chaque pas,
    //    et la valeur finale est la référence gardée dans MESURES.md.
    {
        Monde a;
        Monde b;
        Preparer(a);
        Preparer(b);
        int32 evenements[4] = {0, 0, 0, 0};
        bool identiques = true;
        for (int32 i = 0; i < kNbTirs; ++i) {
            if (!Parallele(a, b, kTirs[i], evenements)) identiques = false;
        }
        Verifier(identiques);
        Verifier(a.Empreinte() == b.Empreinte());
        Verifier(a.Empreinte() == kReference);

        // Le scénario n'est pas vide : il fait jouer tout ce que la logique sait faire.
        Verifier(evenements[static_cast<int32>(TypeEvenement::ChocCapsules)] > 0);
        Verifier(evenements[static_cast<int32>(TypeEvenement::ChocBallon)] > 0);
        Verifier(evenements[static_cast<int32>(TypeEvenement::ChocBord)] > 0);
        Verifier(evenements[static_cast<int32>(TypeEvenement::But)] == 1);
        Verifier(a.score[0] + a.score[1] == 1);
        Verifier(a.toursJoues[0] + a.toursJoues[1] == kNbTirs);
        Verifier(!a.Terminee());
    }

    // 2. Une copie faite par valeur au milieu de la partie reste identique jusqu'au bout.
    {
        Monde c;
        Preparer(c);
        Monde pareil;
        Preparer(pareil);
        for (int32 i = 0; i < kNbTirs / 2; ++i) Parallele(c, pareil, kTirs[i], nullptr);
        Monde d = c;   // copie par valeur de l'état en cours
        Verifier(c.Empreinte() == d.Empreinte());
        bool identiques = true;
        for (int32 i = kNbTirs / 2; i < kNbTirs; ++i) {
            if (!Parallele(c, d, kTirs[i], nullptr)) identiques = false;
        }
        Verifier(identiques);
        Verifier(c.Empreinte() == kReference);
        Verifier(d.Empreinte() == kReference);
    }

    // 3. L'empreinte voit la différence : le dernier tir changé d'une unité donne un autre état final.
    //    (On change le dernier tir et non le premier : un but remet tout à la position de départ,
    //    donc il efface ce qui s'est passé avant lui.)
    {
        Monde e;
        Monde e2;
        Preparer(e);
        Preparer(e2);
        for (int32 i = 0; i < kNbTirs; ++i) {
            Tir t = kTirs[i];
            if (i == kNbTirs - 1) t.vx += 1;
            Parallele(e, e2, t, nullptr);
        }
        Verifier(e.Empreinte() == e2.Empreinte());
        Verifier(e.Empreinte() != kReference);
    }

    return echecs;
}
