// Point d'entrée de Foot Mboa. nkmain est le point d'entrée portable du moteur.

#include "Jeu.h"
#include "NKWindow/NKMain.h"

NKENTSEU_DEFINE_APP_DATA(([]() {
    nkentseu::NkAppData d{};
    d.appName = "Foot Mboa";
    d.appVersion = "0.1.0";
    return d;
})());

int nkmain(const nkentseu::NkEntryState &state) {
    return nkentseu::renderer::NkCanvasApp::Run<foot::Jeu>(state);
}
