#include "Maths.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

int TestMaths() {
    echecs = 0;

    // Cas simples.
    Verifier(RacineEntiere(0) == 0);
    Verifier(RacineEntiere(1) == 1);
    Verifier(RacineEntiere(2) == 1);
    Verifier(RacineEntiere(3) == 1);
    Verifier(RacineEntiere(4) == 2);
    Verifier(RacineEntiere(-5) == 0);

    // Carrés parfaits et leurs voisins : racine(n*n - 1) = n - 1, racine(n*n) = n, racine(n*n + 1) = n.
    const int64 essais[] = {2, 7, 100, 65536, 1000000, 3037000499LL};
    for (int64 n : essais) {
        Verifier(RacineEntiere(n * n) == n);
        Verifier(RacineEntiere(n * n - 1) == n - 1);
        Verifier(RacineEntiere(n * n + 1) == n);
    }

    // Vérification systématique de 0 à 20000 : r*r <= n < (r+1)*(r+1).
    for (int64 n = 0; n <= 20000; ++n) {
        const int64 r = RacineEntiere(n);
        Verifier(r * r <= n && n < (r + 1) * (r + 1));
    }

    // La plus grande valeur utile : la diagonale du terrain, (800 x 65536)^2 + (500 x 65536)^2.
    const int64 g = static_cast<int64>(800) * 65536;
    const int64 h = static_cast<int64>(500) * 65536;
    const int64 r = RacineEntiere(g * g + h * h);
    Verifier(r * r <= g * g + h * h && g * g + h * h < (r + 1) * (r + 1));

    // Distance en virgule fixe : (3, 4) donne exactement 5 ; (1, 1) donne racine de 2.
    Verifier(DistanceFixe(Fixe::DepuisEntier(3), Fixe::DepuisEntier(4)).raw == 5 * 65536);
    Verifier(DistanceFixe(Fixe::DepuisEntier(-3), Fixe::DepuisEntier(4)).raw == 5 * 65536);
    Verifier(DistanceFixe(Fixe::DepuisEntier(0), Fixe::DepuisEntier(0)).raw == 0);
    Verifier(DistanceFixe(Fixe::DepuisEntier(1), Fixe::DepuisEntier(1)).raw == 92681);

    return echecs;
}
