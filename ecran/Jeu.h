#pragma once

// La classe de l'application : elle tient le Monde et le dessine.
// Elle appelle regles/, jamais l'inverse.

#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "Monde.h"

namespace foot {

    class Jeu : public nkentseu::renderer::NkCanvasGuiApp {
    public:
        Jeu();

    protected:
        void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;

    private:
        Monde mMonde;
    };

}
