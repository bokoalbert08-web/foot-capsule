#pragma once

// Sauvegarde d'une partie en octets (décision 7, FORMAT.md). Cette fonction ne touche
// ni un fichier ni un fil : elle transforme un Monde en octets et des octets en Monde.
// C'est ecran/ qui écrit les octets sur le disque. Aucun float ici.

#include "NKCore/NkTypes.h"
#include "Monde.h"
#include "../reseau/Message.h"

namespace foot {

    using namespace nkentseu;

    // En-tête commun (4 octets) : lettres "FS", version du format, type du fichier.
    constexpr uint8 MAGIE_SAUVEGARDE_0 = 0x46;   // 'F'
    constexpr uint8 MAGIE_SAUVEGARDE_1 = 0x53;   // 'S'
    constexpr uint8 VERSION_SAUVEGARDE = 1;

    enum class TypeSauvegarde : uint8 { Partie = 1, Reglages = 2, MeilleursScores = 3 };

    // Emplacements des champs dans le fichier de type Partie (voir FORMAT.md).
    constexpr int32 TAILLE_SAUVEGARDE_PARTIE = 440;
    constexpr int32 DEC_SAUV_CHAMPS = 4;         // étape, trait, tours, ... (11 entiers)
    constexpr int32 DEC_SAUV_BALLON = 48;        // 7 entiers de 4 octets
    constexpr int32 DEC_SAUV_CAPSULES = 76;      // 10 capsules de 32 octets
    constexpr int32 DEC_SAUV_BUTS = 396;         // 2 buts de 16 octets
    constexpr int32 DEC_SAUV_EMPREINTE = 428;    // 8 octets
    constexpr int32 DEC_SAUV_CONTROLE = 436;     // 4 octets : somme de contrôle des octets 0 à 435

    // Écrit des entiers de 4 octets l'un après l'autre, en petit-boutiste.
    struct EcrivainSauvegarde {
        uint8* octets;
        int32 pos;
        void Entier(int32 v) { EcrireI32LE(octets + pos, v); pos += 4; }
        void Valeur(Fixe f) { Entier(f.raw); }
    };

    // Lit des entiers de 4 octets l'un après l'autre, en petit-boutiste.
    struct LecteurSauvegarde {
        const uint8* octets;
        int32 pos;
        int32 Entier() { const int32 v = LireI32LE(octets + pos); pos += 4; return v; }
        Fixe Valeur() { return Fixe::DepuisBrut(Entier()); }
    };

    // Code une partie sur 440 octets. Renvoie 440 en cas de succès, 0 sinon.
    inline int32 CoderPartie(const Monde& m, uint8* tampon, int32 capacite) {
        if (tampon == nullptr || capacite < TAILLE_SAUVEGARDE_PARTIE) return 0;
        for (int32 i = 0; i < TAILLE_SAUVEGARDE_PARTIE; ++i) tampon[i] = 0;

        tampon[0] = MAGIE_SAUVEGARDE_0;
        tampon[1] = MAGIE_SAUVEGARDE_1;
        tampon[2] = VERSION_SAUVEGARDE;
        tampon[3] = static_cast<uint8>(TypeSauvegarde::Partie);

        EcrivainSauvegarde e{tampon, DEC_SAUV_CHAMPS};
        e.Entier(m.etape);
        e.Entier(m.trait);
        e.Entier(m.toursJoues[0]);
        e.Entier(m.toursJoues[1]);
        e.Entier(m.toursParEquipe);
        e.Entier(m.encaisseur);
        e.Entier(static_cast<int32>(m.resultat));
        e.Entier(m.score[0]);
        e.Entier(m.score[1]);
        e.Entier(m.nbCapsules);
        e.Entier(m.nbButs);

        e.pos = DEC_SAUV_BALLON;
        e.Entier(m.ballon.id);
        e.Valeur(m.ballon.pos.x);
        e.Valeur(m.ballon.pos.y);
        e.Valeur(m.ballon.vit.x);
        e.Valeur(m.ballon.vit.y);
        e.Valeur(m.ballon.depart.x);
        e.Valeur(m.ballon.depart.y);

        for (int32 i = 0; i < m.nbCapsules; ++i) {
            const Capsule& c = m.capsules[i];
            e.pos = DEC_SAUV_CAPSULES + 32 * i;
            e.Entier(c.id);
            e.Entier(c.equipe);
            e.Valeur(c.pos.x);
            e.Valeur(c.pos.y);
            e.Valeur(c.vit.x);
            e.Valeur(c.vit.y);
            e.Valeur(c.depart.x);
            e.Valeur(c.depart.y);
        }

        for (int32 i = 0; i < m.nbButs; ++i) {
            const But& b = m.buts[i];
            e.pos = DEC_SAUV_BUTS + 16 * i;
            e.Entier(b.id);
            e.Entier(b.equipe);
            e.Valeur(b.pos.x);
            e.Valeur(b.pos.y);
        }

        EcrireU64LE(tampon + DEC_SAUV_EMPREINTE, m.Empreinte());
        EcrireU32LE(tampon + DEC_SAUV_CONTROLE, SommeControle32(tampon, DEC_SAUV_CONTROLE));
        return TAILLE_SAUVEGARDE_PARTIE;
    }

    // Décode une partie. Ne modifie pas `sortie` si le fichier est refusé : on construit
    // d'abord une partie à part, on la vérifie, et seulement ensuite on la recopie.
    inline bool DecoderPartie(const uint8* tampon, int32 taille, Monde& sortie) {
        if (tampon == nullptr || taille != TAILLE_SAUVEGARDE_PARTIE) return false;
        if (tampon[0] != MAGIE_SAUVEGARDE_0 || tampon[1] != MAGIE_SAUVEGARDE_1) return false;
        if (tampon[2] != VERSION_SAUVEGARDE) return false;
        if (tampon[3] != static_cast<uint8>(TypeSauvegarde::Partie)) return false;
        if (SommeControle32(tampon, DEC_SAUV_CONTROLE) != LireU32LE(tampon + DEC_SAUV_CONTROLE)) return false;

        Monde m;
        LecteurSauvegarde l{tampon, DEC_SAUV_CHAMPS};
        m.etape = l.Entier();
        m.trait = l.Entier();
        m.toursJoues[0] = l.Entier();
        m.toursJoues[1] = l.Entier();
        m.toursParEquipe = l.Entier();
        m.encaisseur = l.Entier();
        const int32 resultat = l.Entier();
        m.score[0] = l.Entier();
        m.score[1] = l.Entier();
        m.nbCapsules = l.Entier();
        m.nbButs = l.Entier();

        // Les valeurs doivent être possibles : on les vérifie avant de s'en servir.
        if (m.etape < 0) return false;
        if (m.trait < 0 || m.trait > 1) return false;
        if (m.toursJoues[0] < 0 || m.toursJoues[1] < 0 || m.toursParEquipe < 1) return false;
        if (m.encaisseur < -1 || m.encaisseur > 1) return false;
        if (resultat < 0 || resultat > 3) return false;
        if (m.score[0] < 0 || m.score[1] < 0) return false;
        if (m.nbCapsules < 0 || m.nbCapsules > MAX_CAPSULES) return false;
        if (m.nbButs < 0 || m.nbButs > MAX_BUTS) return false;
        m.resultat = static_cast<Resultat>(resultat);

        l.pos = DEC_SAUV_BALLON;
        m.ballon.id = l.Entier();
        m.ballon.pos.x = l.Valeur();
        m.ballon.pos.y = l.Valeur();
        m.ballon.vit.x = l.Valeur();
        m.ballon.vit.y = l.Valeur();
        m.ballon.depart.x = l.Valeur();
        m.ballon.depart.y = l.Valeur();

        for (int32 i = 0; i < m.nbCapsules; ++i) {
            Capsule& c = m.capsules[i];
            l.pos = DEC_SAUV_CAPSULES + 32 * i;
            c.id = l.Entier();
            c.equipe = l.Entier();
            if (c.equipe < 0 || c.equipe > 1) return false;
            c.pos.x = l.Valeur();
            c.pos.y = l.Valeur();
            c.vit.x = l.Valeur();
            c.vit.y = l.Valeur();
            c.depart.x = l.Valeur();
            c.depart.y = l.Valeur();
        }

        for (int32 i = 0; i < m.nbButs; ++i) {
            But& b = m.buts[i];
            l.pos = DEC_SAUV_BUTS + 16 * i;
            b.id = l.Entier();
            b.equipe = l.Entier();
            if (b.equipe < 0 || b.equipe > 1) return false;
            b.pos.x = l.Valeur();
            b.pos.y = l.Valeur();
        }

        // Dernière vérification : l'empreinte recalculée doit être celle qui a été enregistrée.
        if (m.Empreinte() != LireU64LE(tampon + DEC_SAUV_EMPREINTE)) return false;

        sortie = m;
        return true;
    }

}
