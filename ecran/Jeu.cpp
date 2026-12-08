#include "Jeu.h"
#include "Theme.h"

namespace foot {

    namespace {
        // Conversion pour dessiner seulement : on ne la renvoie JAMAIS à la logique.
        float32 VersDecimal(Fixe f) {
            return static_cast<float32>(f.raw) / 65536.0f;
        }
    }

    Jeu::Jeu() {
        Config().title = "Foot Mboa";
        Config().width = 960;
        Config().height = 640;
        Config().clearColor = renderer::NkColor2D{kFond.r, kFond.g, kFond.b, 255};

        // Position de départ : 5 capsules par équipe, un ballon au centre.
        const int32 xs[5] = {120, 250, 250, 350, 350};
        const int32 ys[5] = {250, 130, 370, 200, 300};
        for (int32 i = 0; i < 5; ++i) {
            mMonde.AjouterCapsule(1 + i, 0, xs[i], ys[i]);
        }
        for (int32 i = 0; i < 5; ++i) {
            mMonde.AjouterCapsule(6 + i, 1, 800 - xs[i], ys[i]);
        }
        mMonde.PlacerBallon(11, 400, 250);
    }

    void Jeu::OnDraw(nkgui::NkGuiDrawList &dl) {
        const renderer::NkLayoutInfo &lay = Layout();
        const float32 W = static_cast<float32>(lay.width);
        const float32 H = static_cast<float32>(lay.height);

        // Le terrain du monde (800 x 500) est mis à l'échelle pour tenir dans la fenêtre.
        const float32 lm = VersDecimal(mMonde.largeur);
        const float32 hm = VersDecimal(mMonde.hauteur);
        const float32 marge = 40.0f;
        float32 e = (W - 2.0f * marge) / lm;
        const float32 e2 = (H - 2.0f * marge) / hm;
        if (e2 < e) e = e2;
        const float32 ox = (W - lm * e) * 0.5f;
        const float32 oy = (H - hm * e) * 0.5f;

        dl.AddRectFilled(nkgui::NkRect{0.0f, 0.0f, W, H}, kFond);

        // Terrain, ligne médiane, rond central, contour.
        const nkgui::NkRect terrain{ox, oy, lm * e, hm * e};
        dl.AddRectFilled(terrain, kTerrain);
        dl.AddRectFilled(nkgui::NkRect{ox + lm * e * 0.5f - 1.5f, oy, 3.0f, hm * e}, kLigne);
        dl.AddCircle(nkgui::NkVec2(ox + lm * e * 0.5f, oy + hm * e * 0.5f), 60.0f * e, kLigne, 3.0f);
        dl.AddRect(terrain, kLigne, 3.0f);

        // Point central, puis, pour chaque côté : surface de réparation,
        // surface de but et point de penalty. `sens` vaut +1 à gauche et -1 à droite.
        const float32 ym = oy + hm * e * 0.5f;
        dl.AddCircleFilled(nkgui::NkVec2(ox + lm * e * 0.5f, ym), kRayonPoint * e, kLigne);

        for (int32 cote = 0; cote < 2; ++cote) {
            const float32 sens = (cote == 0) ? 1.0f : -1.0f;
            const float32 xLigne = (cote == 0) ? ox : ox + lm * e;

            const float32 pr = kProfondeurReparation * e;
            const float32 lr = kLargeurReparation * e;
            const float32 xr = (sens > 0.0f) ? xLigne : xLigne - pr;
            dl.AddRect(nkgui::NkRect{xr, ym - lr * 0.5f, pr, lr}, kLigne, 3.0f);

            const float32 pb = kProfondeurSurfaceBut * e;
            const float32 lb = kLargeurSurfaceBut * e;
            const float32 xb = (sens > 0.0f) ? xLigne : xLigne - pb;
            dl.AddRect(nkgui::NkRect{xb, ym - lb * 0.5f, pb, lb}, kLigne, 3.0f);

            dl.AddCircleFilled(nkgui::NkVec2(xLigne + sens * kDistancePenalty * e, ym), kRayonPoint * e, kLigne);
        }

        // Les deux buts, sur les bords gauche et droit.
        const float32 hb = 120.0f * e;
        const float32 yb = oy + (hm * e - hb) * 0.5f;
        dl.AddRectFilled(nkgui::NkRect{ox - 14.0f, yb, 14.0f, hb}, kBut);
        dl.AddRectFilled(nkgui::NkRect{ox + lm * e, yb, 14.0f, hb}, kBut);

        // Les capsules : leur position vient du Monde.
        for (int32 i = 0; i < mMonde.nbCapsules; ++i) {
            const Capsule &c = mMonde.capsules[i];
            const nkgui::NkVec2 centre(ox + VersDecimal(c.pos.x) * e, oy + VersDecimal(c.pos.y) * e);
            const float32 r = kRayonCapsule * e;
            dl.AddCircleFilled(centre, r, c.equipe == 0 ? kEquipe0 : kEquipe1);
            dl.AddCircle(centre, r, kContour, 2.0f);
        }

        // Le ballon.
        const nkgui::NkVec2 cb(ox + VersDecimal(mMonde.ballon.pos.x) * e, oy + VersDecimal(mMonde.ballon.pos.y) * e);
        dl.AddCircleFilled(cb, kRayonBallon * e, kBallon);
        dl.AddCircle(cb, kRayonBallon * e, kContour, 2.0f);
    }

}
