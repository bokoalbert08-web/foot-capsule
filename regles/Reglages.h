#pragma once

// Reglages de Foot Mboa (volume et son coupe), codes et decodes en octets (FORMAT.md,
// type 2). Ne touche ni au disque ni a un fil : c'est ecran/ qui ecrit le fichier.
// Aucun float, aucune bibliotheque standard. Reutilise l'en-tete de regles/Sauvegarde.h
// et le codage petit-boutiste / FNV-1a de reseau/Message.h.

#include "NKCore/NkTypes.h"
#include "Sauvegarde.h"
#include "../reseau/Message.h"

namespace foot {

    using namespace nkentseu;

    constexpr int32 TAILLE_SAUVEGARDE_REGLAGES = 16; // 4 en-tete + 8 champs + 4 controle
    constexpr int32 DEC_REG_VOLUME = 4;
    constexpr int32 DEC_REG_SON_COUPE = 8;
    constexpr int32 DEC_REG_CONTROLE = 12;

    constexpr int32 VOLUME_MIN = 0;
    constexpr int32 VOLUME_MAX = 100;

    struct Reglages {
        int32 volume = 100;     // pourcentage entier de 0 a 100
        bool sonCoupe = false;  // vrai si le son est coupe

        bool operator==(const Reglages& b) const {
            return volume == b.volume && sonCoupe == b.sonCoupe;
        }
        bool operator!=(const Reglages& b) const { return !(*this == b); }
    };

    // Code les reglages sur 16 octets. Renvoie 16 en cas de succes, 0 sinon.
    inline int32 CoderReglages(const Reglages& r, uint8* tampon, int32 capacite) {
        if (tampon == nullptr || capacite < TAILLE_SAUVEGARDE_REGLAGES) return 0;
        if (r.volume < VOLUME_MIN || r.volume > VOLUME_MAX) return 0;

        tampon[0] = MAGIE_SAUVEGARDE_0;
        tampon[1] = MAGIE_SAUVEGARDE_1;
        tampon[2] = VERSION_SAUVEGARDE;
        tampon[3] = static_cast<uint8>(TypeSauvegarde::Reglages);

        EcrireI32LE(tampon + DEC_REG_VOLUME, r.volume);
        EcrireI32LE(tampon + DEC_REG_SON_COUPE, r.sonCoupe ? 1 : 0);
        EcrireU32LE(tampon + DEC_REG_CONTROLE, SommeControle32(tampon, DEC_REG_CONTROLE));
        return TAILLE_SAUVEGARDE_REGLAGES;
    }

    // Decode des reglages. Ne modifie pas `sortie` si le tampon est refuse.
    inline bool DecoderReglages(const uint8* tampon, int32 taille, Reglages& sortie) {
        if (tampon == nullptr || taille != TAILLE_SAUVEGARDE_REGLAGES) return false;
        if (tampon[0] != MAGIE_SAUVEGARDE_0 || tampon[1] != MAGIE_SAUVEGARDE_1) return false;
        if (tampon[2] != VERSION_SAUVEGARDE) return false;
        if (tampon[3] != static_cast<uint8>(TypeSauvegarde::Reglages)) return false;
        if (SommeControle32(tampon, DEC_REG_CONTROLE) != LireU32LE(tampon + DEC_REG_CONTROLE)) {
            return false;
        }

        const int32 volume = LireI32LE(tampon + DEC_REG_VOLUME);
        const int32 coupe = LireI32LE(tampon + DEC_REG_SON_COUPE);
        if (volume < VOLUME_MIN || volume > VOLUME_MAX) return false;
        if (coupe != 0 && coupe != 1) return false;

        sortie.volume = volume;
        sortie.sonCoupe = (coupe == 1);
        return true;
    }

}
