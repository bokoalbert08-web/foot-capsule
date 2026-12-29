// Les annonces (début, but, mi-temps, fin) et la remise à neuf de la partie.

#include "Jeu.h"
#include "Theme.h"
#include "NKCanvas/App/NkCanvasTexte.h"
#include "NKContainers/String/NkFormat.h"
#include "NKContainers/String/NkString.h"

namespace foot {

    namespace {
        constexpr int32 kSifflet = 5;   // mêmes numéros que NumeroSon dans Jeu.cpp
        constexpr int32 kFanfare = 6;
        constexpr float32 kDuree = 2.2f;   // secondes, pour toutes les annonces sauf la fin
        constexpr float32 kDureeFin = 7.0f;
    }

    void Jeu::Annoncer(Annonce a) {
        // Une annonce en cours n'est pas coupée : la nouvelle attend (« BUT ! » puis la suite).
        if (mAnnonce != Annonce::Aucune) {
            mSuivante = a;
            return;
        }
        mAnnonce = a;
        mTempsAnnonce = 0.0f;
        mVise = false;
        mSel = -1;
        if (a == Annonce::Debut || a == Annonce::MiTemps) Jouer(kSifflet, 0.8f);
        if (a == Annonce::Fin) Jouer(kFanfare, 1.0f);
    }

    void Jeu::AvancerAnnonce(float32 deltaTime) {
        const float32 dt = deltaTime > 0.1f ? 0.1f : deltaTime;   // le chargement ne mange pas l'annonce
        if (mConfirme > 0.0f) mConfirme -= dt;
        if (mAnnonce == Annonce::Aucune) return;
        mTempsAnnonce += dt;
        if (mTempsAnnonce < (mAnnonce == Annonce::Fin ? kDureeFin : kDuree)) return;
        const Annonce suite = mSuivante;
        mAnnonce = Annonce::Aucune;
        mSuivante = Annonce::Aucune;
        if (suite != Annonce::Aucune) Annoncer(suite);
    }

    void Jeu::DessinerAnnonce(nkentseu::nkgui::NkGuiDrawList &dl, float32 W, float32 H) {
        if (mAnnonce == Annonce::Aucune) return;
        nkgui::NkGuiFont *police = FontTitle();
        if (police == nullptr || police->Face() == nullptr) return;

        const char *titre = "Début du match";
        NkString detail("Coup d'envoi !");
        nkgui_couleur couleur = kSelection;
        if (mAnnonce == Annonce::But) {
            titre = "BUT !";
            detail = NkPrintf("Bleu %d - %d Rouge", mMonde.score[0], mMonde.score[1]);
        } else if (mAnnonce == Annonce::MiTemps) {
            titre = "Mi-temps";
            detail = NkPrintf("Changement de camps  |  Bleu %d - %d Rouge", mMonde.score[0], mMonde.score[1]);
        } else if (mAnnonce == Annonce::Fin) {
            titre = "Fin du match";
            detail = "Match nul";
            if (mMonde.resultat == Resultat::Victoire0) {
                detail = "Victoire de l'équipe bleue !";
                couleur = kEquipe0;
            }
            if (mMonde.resultat == Resultat::Victoire1) {
                detail = "Victoire de l'équipe rouge !";
                couleur = kEquipe1;
            }
            // Confettis : leur position se calcule à partir du temps, sans hasard ni tableau.
            for (int32 i = 0; i < 120; ++i) {
                const float32 vitesse = 90.0f + static_cast<float32>((i * 37) % 140);
                float32 y = static_cast<float32>((i * 97) % 640) + vitesse * mTempsAnnonce;
                while (y > H) y -= H;
                const float32 x = static_cast<float32>((i * 211) % 997) / 997.0f * W;
                dl.AddRectFilled(nkgui::NkRect{x, y, 6.0f, 10.0f}, i % 3 == 0 ? kBallon : couleur);
            }
        }

        // Le bandeau s'ouvre en un quart de seconde, puis le titre grossit.
        float32 t = mTempsAnnonce * 4.0f;
        if (t > 1.0f) t = 1.0f;
        const float32 hb = 150.0f * t;
        dl.AddRectFilled(nkgui::NkRect{0.0f, H * 0.5f - hb * 0.5f, W, hb}, nkgui_couleur(18, 20, 28, 220));
        dl.AddRectFilled(nkgui::NkRect{0.0f, H * 0.5f - hb * 0.5f, W, 5.0f}, couleur);
        dl.AddRectFilled(nkgui::NkRect{0.0f, H * 0.5f + hb * 0.5f - 5.0f, W, 5.0f}, couleur);
        if (t < 1.0f) return;

        float32 echelle = 1.0f + (mTempsAnnonce - 0.25f) * 1.6f;
        if (echelle > 1.8f) echelle = 1.8f;
        const float32 largeur = renderer::NkTexteLargeur(police, titre) * echelle;
        dl.AddTextScaled(police->Face(), police->TexId(), math::NkVec2f((W - largeur) * 0.5f, H * 0.5f), titre,
                         couleur, echelle);
        renderer::NkTexteCentre(dl, FontBody(), W * 0.5f, H * 0.5f + 25.0f, detail.CStr(), kLigne);
    }

}
