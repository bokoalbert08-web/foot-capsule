#include "Monde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

// Scénario écrit d'avance : 2 capsules et un ballon, une pichenette par capsule, 10 pas.
static void Preparer(Monde& m) {
    m.AjouterCapsule(1, 0, 100, 250);
    m.AjouterCapsule(2, 1, 700, 250);
    m.PlacerBallon(3, 400, 250);
    m.AjouterBut(4, 0, 0, 250);
    m.AjouterBut(5, 1, 800, 250);
    m.Pichenette(0, 600, 0);
    m.Pichenette(1, 1500, 300);
}

int TestMonde() {
    echecs = 0;

    Monde a;
    Preparer(a);
    Verifier(a.nbCapsules == 2);
    Verifier(a.nbButs == 2);
    Verifier(a.etape == 0);

    for (int i = 0; i < 10; ++i) a.Pas();
    Verifier(a.etape == 10);

    // Valeurs attendues calculées à l'avance avec la même arithmétique entière.
    Verifier(a.capsules[0].pos.x.raw == 12546177);
    Verifier(a.capsules[0].pos.y.raw == 16384000);
    Verifier(a.capsules[1].pos.x.raw == 45316168);
    Verifier(a.capsules[1].vit.x.raw == -80318019);   // le rebond a inversé la vitesse
    Verifier(a.capsules[1].vit.x.raw < 0);
    Verifier(a.ballon.pos.x.raw == 400 * 65536);      // le ballon n'a pas bougé

    // Rejouer la même partie avec les mêmes entrées donne exactement la même empreinte.
    Monde b;
    Preparer(b);
    for (int i = 0; i < 10; ++i) b.Pas();
    Verifier(a.Empreinte() == b.Empreinte());

    // Une pichenette différente donne une empreinte différente.
    Monde c;
    Preparer(c);
    c.Pichenette(0, 601, 0);
    for (int i = 0; i < 10; ++i) c.Pas();
    Verifier(a.Empreinte() != c.Empreinte());

    // Un monde au repos : tout est arrêté. Juste après une pichenette, non.
    Monde d;
    Preparer(d);
    d.Pichenette(0, 0, 0);
    d.Pichenette(1, 0, 0);
    Verifier(d.TousArretes());
    Verifier(!a.TousArretes());

    // Une petite pichenette (30 unités par seconde) finit par s'arrêter vraiment.
    Monde f;
    f.AjouterCapsule(1, 0, 100, 250);
    f.PlacerBallon(2, 400, 250);
    f.Pichenette(0, 30, 0);
    Verifier(!f.TousArretes());
    int pas = 0;
    while (!f.TousArretes() && pas < 1000) { f.Pas(); ++pas; }
    Verifier(f.TousArretes());
    Verifier(pas > 50 && pas < 400);
    Verifier(f.capsules[0].pos.x.raw > 100 * 65536);   // elle a avancé avant de s'arrêter

    // Le score commence à zéro, et il change l'empreinte (il fait partie de l'état).
    Monde g;
    Preparer(g);
    Verifier(g.score[0] == 0 && g.score[1] == 0);
    Monde h2;
    Preparer(h2);
    h2.score[0] = 1;
    Verifier(g.Empreinte() != h2.Empreinte());

    // Empreinte de référence, commitée : elle doit être la même sur toutes les machines.
    Verifier(a.Empreinte() == 15425231169446512593ULL);

    return echecs;
}
