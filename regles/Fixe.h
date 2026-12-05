#pragma once

// Nombre à virgule fixe 16.16 : un entier de 32 bits dont les 16 derniers
// bits représentent la partie décimale. 1.0 est stocké 65536.
// Aucun float ni double : le résultat est identique sur tous les processeurs.

#include "NKCore/NkTypes.h"

namespace foot {

    using namespace nkentseu;

    struct Fixe {
        int32 raw = 0;

        static Fixe DepuisEntier(int32 n) {
            Fixe f;
            f.raw = n * 65536;
            return f;
        }

        static Fixe DepuisBrut(int32 brut) {
            Fixe f;
            f.raw = brut;
            return f;
        }

        int32 VersEntier() const { return raw / 65536; }

        Fixe operator+(Fixe b) const { return DepuisBrut(raw + b.raw); }
        Fixe operator-(Fixe b) const { return DepuisBrut(raw - b.raw); }
        Fixe operator-() const { return DepuisBrut(-raw); }

        // Le produit est calculé sur 64 bits pour ne pas dépasser.
        Fixe operator*(Fixe b) const {
            const int64 p = static_cast<int64>(raw) * static_cast<int64>(b.raw);
            return DepuisBrut(static_cast<int32>(p / 65536));
        }

        // Division par zéro : on renvoie 0 plutôt que de planter.
        Fixe operator/(Fixe b) const {
            if (b.raw == 0) return DepuisBrut(0);
            const int64 p = static_cast<int64>(raw) * 65536;
            return DepuisBrut(static_cast<int32>(p / b.raw));
        }

        bool operator==(Fixe b) const { return raw == b.raw; }
        bool operator<(Fixe b) const { return raw < b.raw; }
        bool operator>(Fixe b) const { return raw > b.raw; }
    };

}
