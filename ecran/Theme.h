#pragma once

// Les couleurs et les tailles de l'écran : un seul endroit.
// Ces nombres sont des décimaux (float32) : c'est permis ici, car l'écran
// ne fait que dessiner. La logique (regles/) n'en contient aucun.

#include "NKGui/Core/NkGuiTypes.h"

namespace foot {

    using nkgui_couleur = nkentseu::nkgui::NkColor;

    const nkgui_couleur kFond(18, 20, 28);
    const nkgui_couleur kTerrain(36, 110, 66);
    const nkgui_couleur kLigne(235, 235, 235);
    const nkgui_couleur kBut(210, 210, 215);
    const nkgui_couleur kEquipe0(70, 130, 230);
    const nkgui_couleur kEquipe1(225, 85, 75);
    const nkgui_couleur kBallon(250, 250, 250);
    const nkgui_couleur kContour(20, 20, 24);
    const nkgui_couleur kPelouseClaire(44, 124, 76);
    const nkgui_couleur kOmbre(0, 0, 0, 80);
    const nkgui_couleur kReflet(255, 255, 255, 90);

    // Rayons en unités du monde (le terrain fait 800 x 500).
    constexpr nkentseu::float32 kRayonCapsule = 22.0f;
    constexpr nkentseu::float32 kRayonBallon = 12.0f;

    // Surfaces et points du terrain (en unités du monde, terrain de 800 x 500).
    constexpr nkentseu::float32 kProfondeurReparation = 120.0f;
    constexpr nkentseu::float32 kLargeurReparation = 300.0f;
    constexpr nkentseu::float32 kProfondeurSurfaceBut = 42.0f;
    constexpr nkentseu::float32 kLargeurSurfaceBut = 160.0f;
    constexpr nkentseu::float32 kDistancePenalty = 84.0f;
    constexpr nkentseu::float32 kRayonPoint = 4.0f;

    // La visée à la souris (unités du monde).
    const nkgui_couleur kSelection(255, 220, 80);
    const nkgui_couleur kTraitTir(255, 255, 255, 190);
    const nkgui_couleur kFleche(255, 230, 90);
    constexpr nkentseu::float32 kRayonPrise = 30.0f;   // rayon où l'appui attrape une capsule
    constexpr nkentseu::float32 kTirMin = 10.0f;       // en dessous, le geste est annulé
    constexpr nkentseu::float32 kTirMax = 150.0f;      // le tir est plafonné à cette longueur
    constexpr nkentseu::float32 kPuissance = 5.0f;     // vitesse (unités/s) par unité de longueur tirée

}
