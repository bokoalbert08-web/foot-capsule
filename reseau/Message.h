#pragma once

// Messages reseau de Foot Mboa : codage et decodage en octets, sans socket ni fenetre.
// Format fixe en petit-boutiste (little-endian), ecrit par decalages de bits,
// protege par une somme de controle FNV-1a 32 bits. Aucune bibliotheque standard.

#include "NKCore/NkTypes.h"

namespace foot {

    using namespace nkentseu;

    // En-tete commun (4 octets) : magie "FM", version du protocole, type du message.
    constexpr uint8 MAGIE_MESSAGE_0 = 0x46; // 'F'
    constexpr uint8 MAGIE_MESSAGE_1 = 0x4D; // 'M'
    constexpr uint8 VERSION_MESSAGE = 1;

    constexpr int32 TAILLE_ENTETE_MESSAGE = 4;
    constexpr int32 TAILLE_CONTROLE_MESSAGE = 4;
    constexpr int32 TAILLE_MESSAGE_PICHENETTE = 24; // 4 en-tete + 16 donnees + 4 controle
    constexpr int32 TAILLE_MESSAGE_EMPREINTE = 20;  // 4 en-tete + 12 donnees + 4 controle
    constexpr int32 TAILLE_MAX_MESSAGE = 24;

    enum class TypeMessage : uint8 {
        Inconnu = 0,
        Pichenette = 1,
        Empreinte = 2
    };

    // Pichenette envoyee au reseau : numero de tour, indice de capsule, vitesse entiere.
    struct MessagePichenette {
        int32 tour = 0;
        int32 capsule = 0;
        int32 vx = 0;
        int32 vy = 0;

        bool operator==(const MessagePichenette& b) const {
            return tour == b.tour && capsule == b.capsule && vx == b.vx && vy == b.vy;
        }
        bool operator!=(const MessagePichenette& b) const { return !(*this == b); }
    };

    // Empreinte de verification envoyee en fin de tour pour detecter tout desaccord.
    struct MessageEmpreinte {
        int32 tour = 0;
        uint64 empreinte = 0;

        bool operator==(const MessageEmpreinte& b) const {
            return tour == b.tour && empreinte == b.empreinte;
        }
        bool operator!=(const MessageEmpreinte& b) const { return !(*this == b); }
    };

    // Ecriture explicite en petit-boutiste (octet de poids faible en premier).
    inline void EcrireU32LE(uint8* dst, uint32 v) {
        dst[0] = static_cast<uint8>(v & 0xFFu);
        dst[1] = static_cast<uint8>((v >> 8) & 0xFFu);
        dst[2] = static_cast<uint8>((v >> 16) & 0xFFu);
        dst[3] = static_cast<uint8>((v >> 24) & 0xFFu);
    }

    inline uint32 LireU32LE(const uint8* src) {
        return static_cast<uint32>(src[0]) |
               (static_cast<uint32>(src[1]) << 8) |
               (static_cast<uint32>(src[2]) << 16) |
               (static_cast<uint32>(src[3]) << 24);
    }

    inline void EcrireI32LE(uint8* dst, int32 v) {
        EcrireU32LE(dst, static_cast<uint32>(v));
    }

    inline int32 LireI32LE(const uint8* src) {
        return static_cast<int32>(LireU32LE(src));
    }

    inline void EcrireU64LE(uint8* dst, uint64 v) {
        for (int32 k = 0; k < 8; ++k) {
            dst[k] = static_cast<uint8>((v >> (8 * k)) & 0xFFULL);
        }
    }

    inline uint64 LireU64LE(const uint8* src) {
        uint64 v = 0;
        for (int32 k = 0; k < 8; ++k) {
            v |= (static_cast<uint64>(src[k]) << (8 * k));
        }
        return v;
    }

    // Somme de controle FNV-1a 32 bits sur tous les octets precedents du message.
    // Comme 16777619 est impair, toute modification d'un octet change la somme finale.
    inline uint32 SommeControle32(const uint8* donnees, int32 taille) {
        uint32 h = 2166136261u;
        for (int32 i = 0; i < taille; ++i) {
            h ^= static_cast<uint32>(donnees[i]);
            h *= 16777619u;
        }
        return h;
    }

    inline bool VerifierEnveloppe(const uint8* tampon, int32 taille,
                                  int32 tailleAttendue, TypeMessage typeAttendu) {
        if (tampon == nullptr || taille != tailleAttendue) return false;
        if (tampon[0] != MAGIE_MESSAGE_0 || tampon[1] != MAGIE_MESSAGE_1) return false;
        if (tampon[2] != VERSION_MESSAGE) return false;
        if (tampon[3] != static_cast<uint8>(typeAttendu)) return false;

        const int32 tailleUtile = taille - TAILLE_CONTROLE_MESSAGE;
        const uint32 attendu = SommeControle32(tampon, tailleUtile);
        const uint32 recu = LireU32LE(tampon + tailleUtile);
        return attendu == recu;
    }

    // Code une pichenette sur 24 octets. Renvoie 24 en cas de succes, 0 sinon.
    inline int32 CoderPichenette(const MessagePichenette& msg, uint8* tampon, int32 capacite) {
        if (tampon == nullptr || capacite < TAILLE_MESSAGE_PICHENETTE) return 0;

        tampon[0] = MAGIE_MESSAGE_0;
        tampon[1] = MAGIE_MESSAGE_1;
        tampon[2] = VERSION_MESSAGE;
        tampon[3] = static_cast<uint8>(TypeMessage::Pichenette);

        EcrireI32LE(tampon + 4, msg.tour);
        EcrireI32LE(tampon + 8, msg.capsule);
        EcrireI32LE(tampon + 12, msg.vx);
        EcrireI32LE(tampon + 16, msg.vy);

        const uint32 controle = SommeControle32(tampon, 20);
        EcrireU32LE(tampon + 20, controle);
        return TAILLE_MESSAGE_PICHENETTE;
    }

    // Decode une pichenette. Ne modifie pas `out` si le message est invalide ou altere.
    inline bool DecoderPichenette(const uint8* tampon, int32 taille, MessagePichenette& out) {
        if (!VerifierEnveloppe(tampon, taille, TAILLE_MESSAGE_PICHENETTE, TypeMessage::Pichenette)) {
            return false;
        }

        out.tour = LireI32LE(tampon + 4);
        out.capsule = LireI32LE(tampon + 8);
        out.vx = LireI32LE(tampon + 12);
        out.vy = LireI32LE(tampon + 16);
        return true;
    }

    // Code un message d'empreinte sur 20 octets. Renvoie 20 en cas de succes, 0 sinon.
    inline int32 CoderEmpreinte(const MessageEmpreinte& msg, uint8* tampon, int32 capacite) {
        if (tampon == nullptr || capacite < TAILLE_MESSAGE_EMPREINTE) return 0;

        tampon[0] = MAGIE_MESSAGE_0;
        tampon[1] = MAGIE_MESSAGE_1;
        tampon[2] = VERSION_MESSAGE;
        tampon[3] = static_cast<uint8>(TypeMessage::Empreinte);

        EcrireI32LE(tampon + 4, msg.tour);
        EcrireU64LE(tampon + 8, msg.empreinte);

        const uint32 controle = SommeControle32(tampon, 16);
        EcrireU32LE(tampon + 16, controle);
        return TAILLE_MESSAGE_EMPREINTE;
    }

    // Decode un message d'empreinte. Ne modifie pas `out` si le message est invalide ou altere.
    inline bool DecoderEmpreinte(const uint8* tampon, int32 taille, MessageEmpreinte& out) {
        if (!VerifierEnveloppe(tampon, taille, TAILLE_MESSAGE_EMPREINTE, TypeMessage::Empreinte)) {
            return false;
        }

        out.tour = LireI32LE(tampon + 4);
        out.empreinte = LireU64LE(tampon + 8);
        return true;
    }

    // Identifie le type d'un message recu apres verification de l'en-tete, de la taille
    // et de la somme de controle.
    inline bool IdentifierMessage(const uint8* tampon, int32 taille, TypeMessage& outType) {
        if (VerifierEnveloppe(tampon, taille, TAILLE_MESSAGE_PICHENETTE, TypeMessage::Pichenette)) {
            outType = TypeMessage::Pichenette;
            return true;
        }
        if (VerifierEnveloppe(tampon, taille, TAILLE_MESSAGE_EMPREINTE, TypeMessage::Empreinte)) {
            outType = TypeMessage::Empreinte;
            return true;
        }
        return false;
    }

}
