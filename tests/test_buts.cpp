#include "Monde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

static int32 E(int32 n) { return n * 65536; }

// Terrain de base : une capsule par équipe, le ballon au centre, un but de chaque côté.
// L'équipe 0 défend le but de gauche (x = 0), l'équipe 1 celui de droite (x = 800).
static void Preparer(Monde& m) {
    m.AjouterCapsule(1, 0, 100, 250);
    m.AjouterCapsule(2, 1, 700, 250);
    m.PlacerBallon(3, 400, 250);
    m.AjouterBut(4, 0, 0, 250);
    m.AjouterBut(5, 1, 800, 250);
}

// Place le ballon puis le lance ; avance jusqu'à ce que le score change (au plus 200 pas).
static void Tirer(Monde& m, int32 x, int32 y, int32 vx, int32 vy) {
    m.ballon.pos.x = Fixe::DepuisEntier(x);
    m.ballon.pos.y = Fixe::DepuisEntier(y);
    m.ballon.vit.x = Fixe::DepuisEntier(vx);
    m.ballon.vit.y = Fixe::DepuisEntier(vy);
    const int32 avant = m.score[0] + m.score[1];
    for (int32 i = 0; i < 200 && m.score[0] + m.score[1] == avant && !m.Terminee(); ++i) m.Pas();
}

int TestButs() {
    echecs = 0;

    // 1. But à gauche : l'équipe 1 marque, tout revient au départ, l'équipe 0 (qui a encaissé) rengage.
    {
        Monde m;
        Preparer(m);
        m.capsules[0].pos.x = Fixe::DepuisEntier(250);   // on déplace une capsule pour voir la remise en place
        m.capsules[0].vit.x = Fixe::DepuisEntier(40);
        Tirer(m, 30, 250, -300, 0);
        Verifier(m.score[0] == 0 && m.score[1] == 1);
        Verifier(m.ballon.pos.x.raw == E(400) && m.ballon.pos.y.raw == E(250));
        Verifier(m.ballon.vit.x.raw == 0 && m.ballon.vit.y.raw == 0);
        Verifier(m.capsules[0].pos.x.raw == E(100) && m.capsules[0].vit.x.raw == 0);
        Verifier(m.TousArretes());
        Verifier(!m.Terminee());
        m.trait = 1;   // c'est l'équipe 1 qui venait de tirer
        m.FinDuTour();
        Verifier(m.trait == 0);              // l'équipe 0 a encaissé : elle rengage
        Verifier(m.toursJoues[1] == 1);      // le tour de l'équipe 1 est compté
    }

    // 2. But à droite : l'équipe 0 marque, l'équipe 1 rengage.
    {
        Monde m;
        Preparer(m);
        Tirer(m, 770, 250, 300, 0);
        Verifier(m.score[0] == 1 && m.score[1] == 0);
        m.FinDuTour();                       // l'équipe 0 avait le trait
        Verifier(m.trait == 1);
        Verifier(m.toursJoues[0] == 1);
    }

    // 3. Contre le mur, hors de l'ouverture : rebond, pas de but.
    {
        Monde m;
        Preparer(m);
        Tirer(m, 30, 100, -300, 0);
        Verifier(m.score[0] == 0 && m.score[1] == 0);
        Verifier(m.ballon.pos.x.raw >= 0);
        Verifier(m.ballon.vit.x.raw > 0 || m.ballon.pos.x.raw > E(30) - 1);
    }

    // 4. Les poteaux : y = 330 (limite de l'ouverture) donne but, y = 331 non.
    {
        Monde m;
        Preparer(m);
        Tirer(m, 30, 330, -300, 0);
        Verifier(m.score[1] == 1);
        Monde n;
        Preparer(n);
        Tirer(n, 30, 331, -300, 0);
        Verifier(n.score[1] == 0);
        Monde h;
        Preparer(h);
        Tirer(h, 30, 170, -300, 0);
        Verifier(h.score[1] == 1);
        Monde b;
        Preparer(b);
        Tirer(b, 30, 169, -300, 0);
        Verifier(b.score[1] == 0);
    }

    // 5. Sans aucun but déclaré, le ballon rebondit toujours : aucun score possible.
    {
        Monde m;
        m.AjouterCapsule(1, 0, 100, 250);
        m.PlacerBallon(2, 400, 250);
        Tirer(m, 30, 250, -300, 0);
        for (int32 i = 0; i < 100; ++i) m.Pas();
        Verifier(m.score[0] == 0 && m.score[1] == 0);
        Verifier(m.ballon.pos.x.raw >= 0);
    }

    // 6. Un but compté une seule fois : après la remise en place, le score ne bouge plus.
    {
        Monde m;
        Preparer(m);
        Tirer(m, 30, 250, -300, 0);
        for (int32 i = 0; i < 50; ++i) m.Pas();
        Verifier(m.score[0] + m.score[1] == 1);
    }

    // 7. Victoire à 5 buts : la partie s'arrête, le monde est figé, les pichenettes sont refusées.
    {
        Monde m;
        Preparer(m);
        m.score[0] = 4;
        Tirer(m, 770, 250, 300, 0);
        Verifier(m.score[0] == 5);
        Verifier(m.resultat == Resultat::Victoire0 && m.Terminee());
        const int32 etape = m.etape;
        const uint64 avant = m.Empreinte();
        m.Pas();
        Verifier(m.etape == etape && m.Empreinte() == avant);
        m.Pichenette(0, 500, 0);
        Verifier(m.capsules[0].vit.x.raw == 0);
        m.FinDuTour();
        Verifier(m.toursJoues[0] == 0);   // plus rien ne se compte
        // Même chose pour l'équipe 1.
        Monde n;
        Preparer(n);
        n.score[1] = 4;
        Tirer(n, 30, 250, -300, 0);
        Verifier(n.resultat == Resultat::Victoire1);
    }

    // 8. Le trait passe à l'adversaire quand il n'y a pas de but.
    {
        Monde m;
        Preparer(m);
        Verifier(m.trait == 0);
        m.FinDuTour();
        Verifier(m.trait == 1 && m.toursJoues[0] == 1);
        m.FinDuTour();
        Verifier(m.trait == 0 && m.toursJoues[1] == 1);
    }

    // 9. Fin des tours : 2 tours par équipe, soit 4 appels. Le meilleur score gagne, l'égalité est nulle.
    {
        Monde m;
        Preparer(m);
        m.toursParEquipe = 2;
        m.score[0] = 1;
        m.FinDuTour(); m.FinDuTour(); m.FinDuTour();
        Verifier(!m.Terminee());
        m.FinDuTour();
        Verifier(m.resultat == Resultat::Victoire0);

        Monde n;
        Preparer(n);
        n.toursParEquipe = 2;
        n.score[1] = 3;
        n.score[0] = 2;
        for (int32 i = 0; i < 4; ++i) n.FinDuTour();
        Verifier(n.resultat == Resultat::Victoire1);

        Monde e;
        Preparer(e);
        e.toursParEquipe = 2;
        e.score[0] = 2; e.score[1] = 2;
        for (int32 i = 0; i < 4; ++i) e.FinDuTour();
        Verifier(e.resultat == Resultat::Nul && e.Terminee());
    }

    // 10. Le score, le trait et le résultat font partie de l'empreinte.
    {
        Monde a;
        Preparer(a);
        Monde b = a;
        Verifier(a.Empreinte() == b.Empreinte());
        b.FinDuTour();
        Verifier(a.Empreinte() != b.Empreinte());
        Monde c = a;
        c.resultat = Resultat::Nul;
        Verifier(a.Empreinte() != c.Empreinte());
    }

    // 11. Deux copies d'une partie avec un but restent identiques à chaque pas.
    {
        Monde a;
        Preparer(a);
        a.ballon.pos.x = Fixe::DepuisEntier(60);
        a.Pichenette(0, 100, 0);
        a.ballon.vit.x = Fixe::DepuisEntier(-250);
        Monde b = a;
        bool identiques = true;
        for (int32 i = 0; i < 150; ++i) {
            a.Pas();
            b.Pas();
            if (a.Empreinte() != b.Empreinte()) identiques = false;
        }
        Verifier(identiques);
        Verifier(a.score[1] == 1 && b.score[1] == 1);
    }

    return echecs;
}
