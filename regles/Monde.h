#pragma once

// Le monde du jeu : objets, pas de temps fixe, empreinte de l'état.
// Rien de NKWindow, NKCanvas, NKAudio ni NKNetwork ici. Aucun float.

#include "NKCore/NkTypes.h"
#include "Fixe.h"
#include "Maths.h"

namespace foot {

    using namespace nkentseu;

    struct Vec2 {
        Fixe x;
        Fixe y;
    };


    // Issue de la partie : tant qu'elle vaut EnCours, on joue.
    enum class Resultat : int32 { EnCours = 0, Victoire0 = 1, Victoire1 = 2, Nul = 3 };

    // Ce qui s'est passé pendant un pas, pour que l'écran puisse jouer un son.
    // La logique ne joue jamais de son : elle note seulement l'événement et sa force.
    enum class TypeEvenement : int32 { ChocCapsules = 0, ChocBallon = 1, ChocBord = 2, But = 3 };

    struct Evenement {
        TypeEvenement type = TypeEvenement::ChocCapsules;
        int32 intensite = 0;   // vitesse de l'impact, en unités par seconde (0 pour un but)
    };

    constexpr int32 MAX_EVENEMENTS = 32;

    // Famille d'objets : tous ont un identifiant, une position et une vitesse.
    struct Objet {
        int32 id = 0;
        Vec2 pos;
        Vec2 vit;   // en unités par seconde
        Vec2 depart;   // position de départ, retrouvée après chaque but (rengagement)
    };

    struct Capsule : Objet {
        int32 equipe = 0;   // 0 ou 1
    };

    struct Ballon : Objet {
    };

    struct But : Objet {
        int32 equipe = 0;   // l'équipe qui défend ce but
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

        // Les tours : l'équipe qui a le trait, et combien de tours chaque équipe a joués.
        // La durée se compte en tours (10 = match court, 20 = match long), jamais en minutes.
        int32 trait = 0;
        int32 toursJoues[2] = {0, 0};
        int32 toursParEquipe = 10;
        int32 encaisseur = -1;   // équipe qui vient d'encaisser pendant ce tour, -1 sinon
        Resultat resultat = Resultat::EnCours;

        // Les événements du ou des derniers pas. L'écran les lit puis appelle ViderEvenements().
        // Ils ne font pas partie de l'empreinte : ils se déduisent de l'état, ils ne le décident pas.
        Evenement evenements[MAX_EVENEMENTS];
        int32 nbEvenements = 0;

        void ViderEvenements() { nbEvenements = 0; }

        void Signaler(TypeEvenement type, int32 intensite) {
            if (nbEvenements >= MAX_EVENEMENTS) return;   // tableau plein : on perd les plus récents
            evenements[nbEvenements].type = type;
            evenements[nbEvenements].intensite = intensite;
            ++nbEvenements;
        }

        static int32 ButsPourGagner() { return 5; }
        // Demi-ouverture de la cage : le but va de (y du but - 80) à (y du but + 80), soit 160 en tout.
        static Fixe DemiOuvertureBut() { return Fixe::DepuisEntier(80); }

        bool Terminee() const { return resultat != Resultat::EnCours; }

        // Un pas dure 1/60 s : 65536 / 60 = 1092 en brut (arrondi vers zéro).
        static Fixe Dt() { return Fixe::DepuisBrut(1092); }
        // Frottement : la vitesse est multipliée par 0,98 à chaque pas.
        static Fixe Frottement() { return Fixe::DepuisBrut(64225); }

        // Les chocs : rayons (en unités du monde), inverse des masses et restitution.
        // Une capsule est quatre fois plus lourde que le ballon : 1/4 et 1 en virgule fixe.
        static Fixe RayonCapsule() { return Fixe::DepuisEntier(22); }
        static Fixe RayonBallon() { return Fixe::DepuisEntier(12); }
        static Fixe InvMasseCapsule() { return Fixe::DepuisBrut(16384); }   // 0,25
        static Fixe InvMasseBallon() { return Fixe::DepuisEntier(1); }      // 1
        static Fixe Restitution() { return Fixe::DepuisBrut(58982); }       // 0,9 : un choc garde 90 % de la vitesse relative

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
            c.depart = c.pos;
        }

        void PlacerBallon(int32 id, int32 x, int32 y) {
            ballon.id = id;
            ballon.pos.x = Fixe::DepuisEntier(x);
            ballon.pos.y = Fixe::DepuisEntier(y);
            ballon.depart = ballon.pos;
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
            if (Terminee()) return;   // la partie est finie : plus de pichenette
            if (indiceCapsule < 0 || indiceCapsule >= nbCapsules) return;
            capsules[indiceCapsule].vit.x = Fixe::DepuisEntier(vx);
            capsules[indiceCapsule].vit.y = Fixe::DepuisEntier(vy);
        }

        // Renvoie l'indice du but dont la ligne est franchie au point p, ou -1.
        // La ligne est franchie quand p dépasse le bord du terrain (x < 0 ou x > largeur)
        // ET que p.y est entre les poteaux. Hors de l'ouverture, c'est un mur.
        int32 ButTraverse(Vec2 p) const {
            const Fixe zero = Fixe::DepuisEntier(0);
            const Fixe milieu = Fixe::DepuisBrut(largeur.raw / 2);
            for (int32 i = 0; i < nbButs; ++i) {
                const But& b = buts[i];
                const bool gauche = b.pos.x < milieu;
                const bool franchi = gauche ? (p.x < zero) : (p.x > largeur);
                if (!franchi) continue;
                if (!(AbsFixe(p.y - b.pos.y) > DemiOuvertureBut())) return i;
            }
            return -1;
        }

        // Avance un objet mobile d'un pas : déplacement, rebond sur les bords, frottement.
        // Le ballon (peutMarquer) ne rebondit pas dans l'ouverture d'un but : il la traverse.
        void AvancerObjet(Objet& o, bool peutMarquer = false) {
            o.pos.x = o.pos.x + o.vit.x * Dt();
            o.pos.y = o.pos.y + o.vit.y * Dt();

            const Fixe zero = Fixe::DepuisEntier(0);
            const bool passeParBut = peutMarquer && ButTraverse(o.pos) >= 0;
            if (!passeParBut) {
                if (o.pos.x < zero) { o.pos.x = zero; Signaler(TypeEvenement::ChocBord, AbsFixe(o.vit.x).VersEntier()); o.vit.x = -o.vit.x; }
                if (o.pos.x > largeur) { o.pos.x = largeur; Signaler(TypeEvenement::ChocBord, AbsFixe(o.vit.x).VersEntier()); o.vit.x = -o.vit.x; }
                if (o.pos.y < zero) { o.pos.y = zero; Signaler(TypeEvenement::ChocBord, AbsFixe(o.vit.y).VersEntier()); o.vit.y = -o.vit.y; }
                if (o.pos.y > hauteur) { o.pos.y = hauteur; Signaler(TypeEvenement::ChocBord, AbsFixe(o.vit.y).VersEntier()); o.vit.y = -o.vit.y; }
            }

            o.vit.x = o.vit.x * Frottement();
            o.vit.y = o.vit.y * Frottement();

            // Sous le seuil, l'objet s'arrête vraiment : sans cela, la vitesse
            // met plus de dix secondes à tomber à zéro.
            if (AbsFixe(o.vit.x) < SeuilArret()) o.vit.x = Fixe::DepuisEntier(0);
            if (AbsFixe(o.vit.y) < SeuilArret()) o.vit.y = Fixe::DepuisEntier(0);
        }

        // Le choc entre deux objets ronds a et b. Ne fait rien s'ils ne se touchent pas.
        // 1. On les écarte le long de la ligne qui joint leurs centres (le plus léger recule le plus).
        // 2. S'ils se rapprochent, on échange de la vitesse le long de cette ligne (choc élastique amorti).
        void ResoudreChoc(Objet& a, Fixe rayonA, Fixe invMasseA, Objet& b, Fixe rayonB, Fixe invMasseB,
                          TypeEvenement typeChoc = TypeEvenement::ChocCapsules) {
            const Fixe dx = b.pos.x - a.pos.x;
            const Fixe dy = b.pos.y - a.pos.y;
            const Fixe d = DistanceFixe(dx, dy);
            const Fixe somme = rayonA + rayonB;
            if (!(d < somme)) return;     // ils ne se touchent pas
            if (d.raw == 0) return;       // même centre : pas de direction, cas rare ignoré

            // La normale : vecteur de longueur 1 allant de a vers b.
            const Fixe nx = dx / d;
            const Fixe ny = dy / d;

            // 1. Séparation, répartie selon l'inverse des masses.
            const Fixe invSomme = invMasseA + invMasseB;
            const Fixe recouvrement = somme - d;
            const Fixe partA = recouvrement * (invMasseA / invSomme);
            const Fixe partB = recouvrement - partA;
            a.pos.x = a.pos.x - nx * partA;
            a.pos.y = a.pos.y - ny * partA;
            b.pos.x = b.pos.x + nx * partB;
            b.pos.y = b.pos.y + ny * partB;

            // 2. Vitesse : on ne change rien s'ils s'éloignent déjà.
            const Fixe vrel = (a.vit.x - b.vit.x) * nx + (a.vit.y - b.vit.y) * ny;
            if (vrel.raw <= 0) return;
            Signaler(typeChoc, vrel.VersEntier());   // un vrai impact : on le signale à l'écran
            const Fixe impulsion = (vrel * (Fixe::DepuisEntier(1) + Restitution())) / invSomme;
            a.vit.x = a.vit.x - nx * (impulsion * invMasseA);
            a.vit.y = a.vit.y - ny * (impulsion * invMasseA);
            b.vit.x = b.vit.x + nx * (impulsion * invMasseB);
            b.vit.y = b.vit.y + ny * (impulsion * invMasseB);
        }

        // Un pas de simulation. L'ordre est toujours le même : les capsules, puis le ballon,
        // puis les chocs (capsules deux à deux par indice, puis chaque capsule contre le ballon).
        void Pas() {
            if (Terminee()) return;   // partie finie : le monde est figé
            for (int32 i = 0; i < nbCapsules; ++i) AvancerObjet(capsules[i]);
            AvancerObjet(ballon, true);
            for (int32 i = 0; i < nbCapsules; ++i) {
                for (int32 k = i + 1; k < nbCapsules; ++k) {
                    ResoudreChoc(capsules[i], RayonCapsule(), InvMasseCapsule(),
                                 capsules[k], RayonCapsule(), InvMasseCapsule(), TypeEvenement::ChocCapsules);
                }
            }
            for (int32 i = 0; i < nbCapsules; ++i) {
                ResoudreChoc(capsules[i], RayonCapsule(), InvMasseCapsule(),
                             ballon, RayonBallon(), InvMasseBallon(), TypeEvenement::ChocBallon);
            }
            // Un seul contrôle de but par pas, après tous les chocs : un but ne peut pas être compté deux fois.
            const int32 iBut = ButTraverse(ballon.pos);
            if (iBut >= 0) MarquerBut(iBut);
            ++etape;
        }

        // Toutes les capsules et le ballon reviennent à leur position de départ, à l'arrêt.
        void RemettreEnPlace() {
            for (int32 i = 0; i < nbCapsules; ++i) {
                capsules[i].pos = capsules[i].depart;
                capsules[i].vit = Vec2{};
            }
            ballon.pos = ballon.depart;
            ballon.vit = Vec2{};
        }

        // Le ballon a franchi le but numéro iBut : l'autre équipe marque, tout revient au départ,
        // et l'équipe qui a encaissé rengagera (le trait change à la fin du tour, dans FinDuTour).
        void MarquerBut(int32 iBut) {
            const int32 perdant = buts[iBut].equipe;   // l'équipe qui défendait ce but
            const int32 gagnant = 1 - perdant;
            ++score[gagnant];
            Signaler(TypeEvenement::But, 0);
            RemettreEnPlace();
            encaisseur = perdant;
            if (score[gagnant] >= ButsPourGagner()) {
                resultat = (gagnant == 0) ? Resultat::Victoire0 : Resultat::Victoire1;
            }
        }

        // Fin du match au nombre de tours : meilleur score gagne, score égal = nul.
        void Conclure() {
            if (score[0] > score[1]) resultat = Resultat::Victoire0;
            else if (score[1] > score[0]) resultat = Resultat::Victoire1;
            else resultat = Resultat::Nul;
        }

        // À appeler quand tout s'est arrêté après une pichenette : compte le tour et passe le trait.
        // Après un but, c'est l'équipe qui a encaissé qui rengage ; sinon le trait passe à l'adversaire.
        void FinDuTour() {
            if (Terminee()) return;
            ++toursJoues[trait];
            if (encaisseur >= 0) {
                trait = encaisseur;
                encaisseur = -1;
            } else {
                trait = 1 - trait;
            }
            if (toursJoues[0] >= toursParEquipe && toursJoues[1] >= toursParEquipe) Conclure();
        }

        // Mi-temps : en seconde période, le premier but est défendu par l'équipe 1.
        // Cela se lit dans l'état déjà sauvegardé : le format du fichier ne change pas.
        bool SecondeMiTemps() const { return nbButs > 0 && buts[0].equipe == 1; }

        // Vrai quand chaque équipe a joué la moitié de ses tours et que les camps n'ont pas changé.
        bool MiTempsAFaire() const {
            const int32 moitie = toursParEquipe / 2;
            return !Terminee() && !SecondeMiTemps() && toursJoues[0] >= moitie && toursJoues[1] >= moitie;
        }

        // Change les camps : les buts et les positions de départ sont échangés,
        // et l'équipe 1 donne le coup d'envoi de la seconde période.
        void ChangerDeCamp() {
            for (int32 i = 0; i < nbButs; ++i) buts[i].equipe = 1 - buts[i].equipe;
            for (int32 i = 0; i < nbCapsules; ++i) capsules[i].depart.x = largeur - capsules[i].depart.x;
            RemettreEnPlace();
            encaisseur = -1;
            trait = 1;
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
            h = Mixer(h, trait);
            h = Mixer(h, toursJoues[0]);
            h = Mixer(h, toursJoues[1]);
            h = Mixer(h, encaisseur);
            h = Mixer(h, static_cast<int32>(resultat));
            for (int32 i = 0; i < nbCapsules; ++i) {
                h = MixerObjet(h, capsules[i]);
                h = Mixer(h, capsules[i].equipe);
            }
            h = MixerObjet(h, ballon);
            return h;
        }
    };

}
