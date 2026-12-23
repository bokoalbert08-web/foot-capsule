#pragma once

// Le stockage de la partie sur le disque (décision 7, FORMAT.md). C'est l'écran qui touche
// aux fichiers ; regles/Sauvegarde.h, lui, ne fait que transformer la partie en octets.
//
// Trois fichiers dans le dossier de données de l'utilisateur (sous-dossier FootMboa) :
//   partie.tmp : la sauvegarde en cours d'écriture
//   partie.sav : la dernière sauvegarde complète
//   partie.bak : l'avant-dernière, gardée comme secours

#include "NKCore/NkTypes.h"
#include "Sauvegarde.h"

namespace foot {

    // Enregistre la partie. Renvoie vrai si la nouvelle sauvegarde est en place.
    bool EcrirePartie(const Monde& m);

    // Cherche une sauvegarde valide (le fichier temporaire, puis la sauvegarde, puis la copie
    // de secours) et la met dans `sortie`. Renvoie faux s'il n'y en a aucune ; `sortie` n'est
    // alors pas modifiée.
    bool LirePartie(Monde& sortie);

    // Supprime les fichiers de sauvegarde (par exemple quand la partie est terminée).
    void EffacerPartie();

}
