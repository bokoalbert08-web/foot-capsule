// La mi-temps : quand elle arrive, et ce que change le changement de camps.
#include "Monde.h"
#include "Sauvegarde.h"

using namespace foot;

int TestMiTemps() {
    int echecs = 0;
    auto Verifier = [&](bool ok) { if (!ok) ++echecs; };

    Monde m;
    m.AjouterCapsule(1, 0, 120, 250);
    m.AjouterCapsule(2, 1, 680, 250);
    m.PlacerBallon(3, 400, 250);
    m.AjouterBut(4, 0, 0, 250);
    m.AjouterBut(5, 1, 800, 250);
    m.toursParEquipe = 20;

    for (int i = 0; i < 19; ++i) m.FinDuTour();
    Verifier(!m.MiTempsAFaire());
    m.FinDuTour();
    Verifier(m.MiTempsAFaire());

    m.ChangerDeCamp();
    Verifier(m.SecondeMiTemps());
    Verifier(!m.MiTempsAFaire());
    Verifier(m.trait == 1);
    Verifier(m.capsules[0].pos.x.raw == 680 * 65536);
    Verifier(m.capsules[1].pos.x.raw == 120 * 65536);
    Verifier(m.buts[0].equipe == 1 && m.buts[1].equipe == 0);

    // La seconde mi-temps survit à une sauvegarde.
    uint8 octets[TAILLE_SAUVEGARDE_PARTIE];
    Monde relu;
    Verifier(CoderPartie(m, octets, TAILLE_SAUVEGARDE_PARTIE) == TAILLE_SAUVEGARDE_PARTIE);
    Verifier(DecoderPartie(octets, TAILLE_SAUVEGARDE_PARTIE, relu));
    Verifier(relu.SecondeMiTemps());

    // Après le changement, un ballon qui sort à gauche donne un but à l'équipe 0.
    m.ballon.pos.x = Fixe::DepuisEntier(-1);
    m.MarquerBut(0);
    Verifier(m.score[0] == 1);

    m.encaisseur = -1;   // ce but forcé ne doit pas modifier l'alternance
    for (int i = 0; i < 20; ++i) m.FinDuTour();
    Verifier(m.Terminee());
    return echecs;
}
