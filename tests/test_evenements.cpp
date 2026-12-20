#include "Monde.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

// Cherche le premier événement d'un type donné ; renvoie son intensité, ou -1 s'il n'y en a pas.
static int32 Chercher(const Monde& m, TypeEvenement type) {
    for (int32 i = 0; i < m.nbEvenements; ++i) {
        if (m.evenements[i].type == type) return m.evenements[i].intensite;
    }
    return -1;
}

static void Preparer(Monde& m) {
    m.AjouterCapsule(1, 0, 100, 250);
    m.AjouterCapsule(2, 1, 700, 250);
    m.PlacerBallon(3, 400, 250);
    m.AjouterBut(4, 0, 0, 250);
    m.AjouterBut(5, 1, 800, 250);
}

int TestEvenements() {
    echecs = 0;

    // 1. Choc capsule/ballon : la capsule arrive sur le ballon immobile.
    {
        Monde m;
        Preparer(m);
        m.capsules[0].pos.x = Fixe::DepuisEntier(360);
        m.capsules[0].vit.x = Fixe::DepuisEntier(400);
        for (int32 i = 0; i < 30; ++i) m.Pas();
        Verifier(Chercher(m, TypeEvenement::ChocBallon) > 0);
        Verifier(Chercher(m, TypeEvenement::ChocCapsules) == -1);
    }

    // 2. Choc capsule/capsule : deux capsules face à face.
    {
        Monde m;
        m.AjouterCapsule(1, 0, 300, 100);
        m.AjouterCapsule(2, 1, 360, 100);
        m.PlacerBallon(3, 400, 400);
        m.capsules[0].vit.x = Fixe::DepuisEntier(300);
        m.capsules[1].vit.x = Fixe::DepuisEntier(-300);
        for (int32 i = 0; i < 30; ++i) m.Pas();
        Verifier(Chercher(m, TypeEvenement::ChocCapsules) > 0);
    }

    // 3. Rebond sur le bord, hors de l'ouverture du but : un événement ChocBord.
    {
        Monde m;
        Preparer(m);
        m.ballon.pos.x = Fixe::DepuisEntier(30);
        m.ballon.pos.y = Fixe::DepuisEntier(100);
        m.ballon.vit.x = Fixe::DepuisEntier(-300);
        for (int32 i = 0; i < 20; ++i) m.Pas();
        Verifier(Chercher(m, TypeEvenement::ChocBord) > 0);
        Verifier(Chercher(m, TypeEvenement::But) == -1);
    }

    // 4. But : un événement But, et aucun ChocBord (le ballon traverse l'ouverture).
    {
        Monde m;
        Preparer(m);
        m.ballon.pos.x = Fixe::DepuisEntier(30);
        m.ballon.pos.y = Fixe::DepuisEntier(250);
        m.ballon.vit.x = Fixe::DepuisEntier(-300);
        for (int32 i = 0; i < 100 && m.score[1] == 0; ++i) m.Pas();
        Verifier(m.score[1] == 1);
        Verifier(Chercher(m, TypeEvenement::But) == 0);
        Verifier(Chercher(m, TypeEvenement::ChocBord) == -1);
    }

    // 5. ViderEvenements remet le compteur à zéro.
    {
        Monde m;
        m.Signaler(TypeEvenement::ChocBord, 50);
        Verifier(m.nbEvenements == 1);
        m.ViderEvenements();
        Verifier(m.nbEvenements == 0);
    }

    // 6. Le tableau ne déborde jamais : au-delà de la limite, on perd les plus récents.
    {
        Monde m;
        for (int32 i = 0; i < 100; ++i) m.Signaler(TypeEvenement::ChocBord, i);
        Verifier(m.nbEvenements == MAX_EVENEMENTS);
        Verifier(m.evenements[MAX_EVENEMENTS - 1].intensite == MAX_EVENEMENTS - 1);
    }

    // 7. Les événements ne changent pas l'empreinte, et la partie reste identique sur deux copies.
    {
        Monde a;
        Preparer(a);
        a.capsules[0].pos.x = Fixe::DepuisEntier(360);
        a.capsules[0].vit.x = Fixe::DepuisEntier(400);
        Monde b = a;
        bool identiques = true;
        for (int32 i = 0; i < 60; ++i) {
            a.Pas();
            b.Pas();
            if (i % 3 == 0) b.ViderEvenements();   // b vide ses événements, pas a
            if (a.Empreinte() != b.Empreinte()) identiques = false;
        }
        Verifier(identiques);
    }

    return echecs;
}
