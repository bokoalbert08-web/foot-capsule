#include "Fixe.h"

using namespace foot;

static int echecs = 0;

static void Verifier(bool ok) {
    if (!ok) ++echecs;
}

int TestFixe() {
    echecs = 0;

    const Fixe a = Fixe::DepuisEntier(3);
    const Fixe b = Fixe::DepuisEntier(4);
    const Fixe demi = Fixe::DepuisBrut(32768);

    Verifier((a + b).raw == 7 * 65536);
    Verifier((a - b).raw == -65536);
    Verifier((a * b).raw == 12 * 65536);
    Verifier((b / a).raw == 87381);
    Verifier((a * demi).raw == 98304);
    Verifier((Fixe::DepuisEntier(-3) * demi).raw == -98304);
    Verifier((a / Fixe::DepuisEntier(0)).raw == 0);
    Verifier(Fixe::DepuisEntier(-5).VersEntier() == -5);

    return echecs;
}
