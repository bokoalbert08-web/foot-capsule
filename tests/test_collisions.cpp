#include "Monde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

// Vrai si deux valeurs en virgule fixe sont égales à tolerance près (en brut ; 655 = 0,01 unité).
static bool Proche(Fixe a, Fixe b, int32 tolerance) {
    const int32 ecart = a.raw - b.raw;
    return (ecart < 0 ? -ecart : ecart) <= tolerance;
}

static Capsule Cap(int32 x, int32 y, int32 vx, int32 vy) {
    Capsule c;
    c.pos.x = Fixe::DepuisEntier(x);
    c.pos.y = Fixe::DepuisEntier(y);
    c.vit.x = Fixe::DepuisEntier(vx);
    c.vit.y = Fixe::DepuisEntier(vy);
    return c;
}

static void Choc(Monde& m, Capsule& a, Capsule& b) {
    m.ResoudreChoc(a, Monde::RayonCapsule(), Monde::InvMasseCapsule(),
                   b, Monde::RayonCapsule(), Monde::InvMasseCapsule());
}

int TestCollisions() {
    echecs = 0;
    Monde m;

    // 1. Deux capsules de même masse, tête-bêche, recouvrement de 4 unités.
    //    a (vitesse 200) frappe b (immobile) : la quantité de mouvement est conservée,
    //    et il reste 10 % de vitesse relative après le choc (restitution 0,9).
    {
        Capsule a = Cap(100, 100, 200, 0);
        Capsule b = Cap(140, 100, 0, 0);
        Choc(m, a, b);
        Verifier(Proche(a.vit.x, Fixe::DepuisEntier(10), 655));
        Verifier(Proche(b.vit.x, Fixe::DepuisEntier(190), 655));
        Verifier(Proche(a.vit.x + b.vit.x, Fixe::DepuisEntier(200), 65));
        // Les capsules sont remises à la distance de contact : 22 + 22 = 44.
        const Fixe d = DistanceFixe(b.pos.x - a.pos.x, b.pos.y - a.pos.y);
        Verifier(Proche(d, Fixe::DepuisEntier(44), 65));
    }

    // 2. Pas de contact : rien ne change, au bit près.
    {
        Capsule a = Cap(100, 100, 200, 0);
        Capsule b = Cap(160, 100, 0, 0);
        Choc(m, a, b);
        Verifier(a.pos.x.raw == 100 * 65536 && b.pos.x.raw == 160 * 65536);
        Verifier(a.vit.x.raw == 200 * 65536 && b.vit.x.raw == 0);
    }

    // 3. Elles se touchent mais s'éloignent déjà : on les écarte, sans changer les vitesses.
    {
        Capsule a = Cap(100, 100, -50, 0);
        Capsule b = Cap(140, 100, 50, 0);
        Choc(m, a, b);
        Verifier(a.vit.x.raw == -50 * 65536 && b.vit.x.raw == 50 * 65536);
        Verifier(Proche(DistanceFixe(b.pos.x - a.pos.x, b.pos.y - a.pos.y), Fixe::DepuisEntier(44), 65));
    }

    // 4. Même centre : pas de direction possible, on ne fait rien (et on ne plante pas).
    {
        Capsule a = Cap(100, 100, 200, 0);
        Capsule b = Cap(100, 100, 0, 0);
        Choc(m, a, b);
        Verifier(a.vit.x.raw == 200 * 65536 && b.vit.x.raw == 0);
    }

    // 5. Capsule (masse 4) contre ballon (masse 1) : le ballon repart plus vite que la capsule,
    //    et 4 x vitesse(capsule) + 1 x vitesse(ballon) = 4 x 200 = 800 (conservation).
    {
        Capsule a = Cap(100, 100, 200, 0);
        Ballon ballon;
        ballon.pos.x = Fixe::DepuisEntier(130);
        ballon.pos.y = Fixe::DepuisEntier(100);
        m.ResoudreChoc(a, Monde::RayonCapsule(), Monde::InvMasseCapsule(),
                       ballon, Monde::RayonBallon(), Monde::InvMasseBallon());
        Verifier(ballon.vit.x > a.vit.x);
        Verifier(Proche(a.vit.x, Fixe::DepuisEntier(124), 655));
        Verifier(Proche(ballon.vit.x, Fixe::DepuisEntier(304), 655));
        Verifier(Proche(Fixe::DepuisEntier(4) * a.vit.x + ballon.vit.x, Fixe::DepuisEntier(800), 655));
        Verifier(Proche(DistanceFixe(ballon.pos.x - a.pos.x, ballon.pos.y - a.pos.y), Fixe::DepuisEntier(34), 65));
    }

    // 6. Choc oblique : la ligne des centres est un triangle 3-4-5 (normale 0,6 ; 0,8).
    //    Calcul à la main : vitesse relative le long de la normale = 100 x 0,6 = 60 ;
    //    impulsion = 60 x 1,9 / 0,5 = 228 ; a perd 228 x 0,25 = 57 le long de la normale,
    //    soit (34,2 ; 45,6), et b gagne la même chose.
    {
        Capsule a = Cap(100, 100, 100, 0);
        Capsule b = Cap(124, 132, 0, 0);
        Choc(m, a, b);
        Verifier(Proche(a.vit.x, Fixe::DepuisBrut(4312269), 655));    //  65,8
        Verifier(Proche(a.vit.y, Fixe::DepuisBrut(-2988442), 655));   // -45,6
        Verifier(Proche(b.vit.x, Fixe::DepuisBrut(2241331), 655));    //  34,2
        Verifier(Proche(b.vit.y, Fixe::DepuisBrut(2988442), 655));    //  45,6
    }

    // 7. Symétrie : échanger le rôle de a et de b donne exactement le même résultat pour chaque capsule.
    {
        Capsule a1 = Cap(100, 100, 200, 0), b1 = Cap(124, 132, 0, 0);
        Capsule a2 = Cap(100, 100, 200, 0), b2 = Cap(124, 132, 0, 0);
        Choc(m, a1, b1);
        Choc(m, b2, a2);
        Verifier(a1.vit.x.raw == a2.vit.x.raw && a1.vit.y.raw == a2.vit.y.raw);
        Verifier(b1.vit.x.raw == b2.vit.x.raw && b1.vit.y.raw == b2.vit.y.raw);
        Verifier(a1.pos.x.raw == a2.pos.x.raw && a1.pos.y.raw == a2.pos.y.raw);
    }

    // 8. Par Pas() : une capsule lancée touche le ballon, qui se met à bouger ;
    //    puis tout finit par s'arrêter.
    {
        Monde w;
        w.AjouterCapsule(1, 0, 300, 250);
        w.PlacerBallon(2, 400, 250);
        w.Pichenette(0, 400, 0);
        int32 premier = -1;
        int32 pas = 0;
        while (pas < 1000 && !(pas > 5 && w.TousArretes())) {
            w.Pas();
            ++pas;
            if (premier < 0 && w.ballon.vit.x.raw != 0) premier = pas;
        }
        Verifier(premier > 0 && premier < 30);
        Verifier(w.TousArretes());
        Verifier(w.ballon.pos.x > Fixe::DepuisEntier(400));
    }

    // 9. Deux copies de la même partie, avec des chocs de toutes sortes, restent identiques à chaque pas.
    {
        Monde a;
        a.AjouterCapsule(1, 0, 200, 200);
        a.AjouterCapsule(2, 0, 250, 300);
        a.AjouterCapsule(3, 1, 400, 220);
        a.AjouterCapsule(4, 1, 450, 300);
        a.PlacerBallon(5, 350, 250);
        a.Pichenette(0, 500, 60);
        a.Pichenette(3, -450, 20);
        Monde b = a;
        bool identiques = true;
        for (int32 i = 0; i < 400; ++i) {
            a.Pas();
            b.Pas();
            if (a.Empreinte() != b.Empreinte()) identiques = false;
        }
        Verifier(identiques);
        // Une pichenette légèrement différente change le résultat.
        Monde c;
        c.AjouterCapsule(1, 0, 200, 200);
        c.AjouterCapsule(2, 0, 250, 300);
        c.AjouterCapsule(3, 1, 400, 220);
        c.AjouterCapsule(4, 1, 450, 300);
        c.PlacerBallon(5, 350, 250);
        c.Pichenette(0, 501, 60);
        c.Pichenette(3, -450, 20);
        for (int32 i = 0; i < 400; ++i) c.Pas();
        Verifier(a.Empreinte() != c.Empreinte());
    }

    return echecs;
}
