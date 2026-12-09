#pragma once

// Le monde du jeu : objets, pas de temps fixe, empreinte de l'état.
// Rien de NKWindow, NKCanvas, NKAudio ni NKNetwork ici. Aucun float.

#include "NKCore/NkTypes.h"
#include "Fixe.h"

namespace foot {

    using namespace nkentseu;

    struct Vec2 {
        Fixe x;
        Fixe y;
    };

    enum class Genre : int32 { Capsule = 0, Ballon = 1, But = 2 };

    // Famille d'objets : tous ont un identifiant, un genre, une position et une vitesse.
    struct Objet {
        int32 id = 0;
        Genre genre = Genre::Capsule;
        Vec2 pos;
        Vec2 vit;   // en unités par seconde
    };

    struct Capsule : Objet {
        int32 equipe = 0;   // 0 ou 1
        Capsule() { genre = Genre::Capsule; }
    };

    struct Ballon : Objet {
        Ballon() { genre = Genre::Ballon; }
    };

    struct But : Objet {
        int32 equipe = 0;   // l'équipe qui défend ce but
        But() { genre = Genre::But; }
    };

    constexpr int32 MAX_CAPSULES = 10;
    constexpr int32 MAX_BUTS = 2;

    struct Monde {
        Fixe largeur = Fixe::DepuisEntier(800);
        Fixe hauteur = Fixe::DepuisEntier(500);

        Capsule capsules[MAX_CAPSULES];
        int32 nbCapsules = 0;
        Ballon ballon;
        But buts[MAX_BUTS];
        int32 nbButs = 0;

        int32 etape = 0;   // nombre de pas déjà joués

        // Le score : buts marqués par l'équipe 0 (bleue) et l'équipe 1 (rouge).
        int32 score[2] = {0, 0};

        // Un pas dure 1/60 s : 65536 / 60 = 1092 en brut (arrondi vers zéro).
        static Fixe Dt() { return Fixe::DepuisBrut(1092); }
        // Frottement : la vitesse est multipliée par 0,98 à chaque pas.
        static Fixe Frottement() { return Fixe::DepuisBrut(64225); }

        // Vitesse en dessous de laquelle un objet est considéré à l'arrêt : 2 unités par seconde.
        static Fixe SeuilArret() { return Fixe::DepuisEntier(2); }

        static Fixe AbsFixe(Fixe f) { return f.raw < 0 ? -f : f; }

        // Vrai quand plus rien ne bouge : c'est le moment où le tour peut passer à l'autre joueur.
        bool TousArretes() const {
            for (int32 i = 0; i < nbCapsules; ++i) {
                if (capsules[i].vit.x.raw != 0 || capsules[i].vit.y.raw != 0) return false;
            }
            return ballon.vit.x.raw == 0 && ballon.vit.y.raw == 0;
        }

        void AjouterCapsule(int32 id, int32 equipe, int32 x, int32 y) {
            if (nbCapsules >= MAX_CAPSULES) return;
            Capsule& c = capsules[nbCapsules++];
            c.id = id;
            c.equipe = equipe;
            c.pos.x = Fixe::DepuisEntier(x);
            c.pos.y = Fixe::DepuisEntier(y);
        }

        void PlacerBallon(int32 id, int32 x, int32 y) {
            ballon.id = id;
            ballon.pos.x = Fixe::DepuisEntier(x);
            ballon.pos.y = Fixe::DepuisEntier(y);
        }

        void AjouterBut(int32 id, int32 equipe, int32 x, int32 y) {
            if (nbButs >= MAX_BUTS) return;
            But& b = buts[nbButs++];
            b.id = id;
            b.equipe = equipe;
            b.pos.x = Fixe::DepuisEntier(x);
            b.pos.y = Fixe::DepuisEntier(y);
        }

        // La pichenette : donne une vitesse à une capsule (vx, vy en unités par seconde).
        void Pichenette(int32 indiceCapsule, int32 vx, int32 vy) {
            if (indiceCapsule < 0 || indiceCapsule >= nbCapsules) return;
            capsules[indiceCapsule].vit.x = Fixe::DepuisEntier(vx);
            capsules[indiceCapsule].vit.y = Fixe::DepuisEntier(vy);
        }

        // Avance un objet mobile d'un pas : déplacement, rebond sur les bords, frottement.
        void AvancerObjet(Objet& o) {
            o.pos.x = o.pos.x + o.vit.x * Dt();
            o.pos.y = o.pos.y + o.vit.y * Dt();

            const Fixe zero = Fixe::DepuisEntier(0);
            if (o.pos.x < zero) { o.pos.x = zero; o.vit.x = -o.vit.x; }
            if (o.pos.x > largeur) { o.pos.x = largeur; o.vit.x = -o.vit.x; }
            if (o.pos.y < zero) { o.pos.y = zero; o.vit.y = -o.vit.y; }
            if (o.pos.y > hauteur) { o.pos.y = hauteur; o.vit.y = -o.vit.y; }

            o.vit.x = o.vit.x * Frottement();
            o.vit.y = o.vit.y * Frottement();

            // Sous le seuil, l'objet s'arrête vraiment : sans cela, la vitesse
            // met plus de dix secondes à tomber à zéro.
            if (AbsFixe(o.vit.x) < SeuilArret()) o.vit.x = Fixe::DepuisEntier(0);
            if (AbsFixe(o.vit.y) < SeuilArret()) o.vit.y = Fixe::DepuisEntier(0);
        }

        // Un pas de simulation. L'ordre est toujours le même : capsules, puis ballon.
        void Pas() {
            for (int32 i = 0; i < nbCapsules; ++i) AvancerObjet(capsules[i]);
            AvancerObjet(ballon);
            ++etape;
        }

        // Empreinte FNV-1a 64 bits de tout l'état, octet par octet
        // (elle ne dépend donc pas de l'ordre des octets du processeur).
        static uint64 Mixer(uint64 h, int32 valeur) {
            const uint32 u = static_cast<uint32>(valeur);
            for (int32 k = 0; k < 4; ++k) {
                const uint8 octet = static_cast<uint8>((u >> (8 * k)) & 0xFF);
                h ^= static_cast<uint64>(octet);
                h *= 1099511628211ULL;
            }
            return h;
        }

        static uint64 MixerObjet(uint64 h, const Objet& o) {
            h = Mixer(h, o.id);
            h = Mixer(h, o.pos.x.raw);
            h = Mixer(h, o.pos.y.raw);
            h = Mixer(h, o.vit.x.raw);
            h = Mixer(h, o.vit.y.raw);
            return h;
        }

        uint64 Empreinte() const {
            uint64 h = 14695981039346656037ULL;
            h = Mixer(h, etape);
            h = Mixer(h, nbCapsules);
            h = Mixer(h, score[0]);
            h = Mixer(h, score[1]);
            for (int32 i = 0; i < nbCapsules; ++i) {
                h = MixerObjet(h, capsules[i]);
                h = Mixer(h, capsules[i].equipe);
            }
            h = MixerObjet(h, ballon);
            return h;
        }
    };

}
