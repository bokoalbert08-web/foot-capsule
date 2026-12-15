#pragma once

// Mathématiques entières de la logique : aucun float, aucun double.
// Le résultat est identique sur tous les processeurs.

#include "NKCore/NkTypes.h"
#include "Fixe.h"

namespace foot {

    using namespace nkentseu;

    // Racine carrée entière : le plus grand r tel que r * r <= n.
    // Méthode de Newton sur des entiers 64 bits ; renvoie 0 si n <= 0.
    inline int64 RacineEntiere(int64 n) {
        if (n <= 0) return 0;
        int64 x = n;
        int64 y = (x + 1) / 2;
        while (y < x) {
            x = y;
            y = (x + n / x) / 2;
        }
        return x;
    }

    // Longueur du vecteur (dx, dy), en virgule fixe.
    // (dx.raw)^2 + (dy.raw)^2 est le carré de la longueur multipliée par 65536 :
    // sa racine entière est donc directement la longueur en virgule fixe.
    inline Fixe DistanceFixe(Fixe dx, Fixe dy) {
        const int64 a = static_cast<int64>(dx.raw);
        const int64 b = static_cast<int64>(dy.raw);
        return Fixe::DepuisBrut(static_cast<int32>(RacineEntiere(a * a + b * b)));
    }

}
