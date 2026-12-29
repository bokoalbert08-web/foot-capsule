#pragma once

// La classe de l'application : elle tient le Monde, le dessine et lit la souris.
// Elle appelle regles/, jamais l'inverse.

#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKEvent/NkPointerEvent.h"
#include "NKAudio/NkAudio.h"
#include "Stockage.h"
#include "Monde.h"

namespace foot {

    // Les grandes annonces affichées au milieu de l'écran.
    enum class Annonce : int32 { Aucune = 0, Debut, But, MiTemps, Fin };

    class Jeu : public nkentseu::renderer::NkCanvasGuiApp {
    public:
        Jeu();
        ~Jeu();

    protected:
        void OnTick(nkentseu::float32 deltaTime) override;
        bool OnGuiInit() override;
        void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
        bool OnPointer(const nkentseu::NkPointer &p) override;

    private:
        // Transforme la visée en pichenette entière. Faux si le geste est trop court.
        bool CalculerTir(int32 &vx, int32 &vy) const;

        // Mesure du temps d'image (durée entre deux images), affichée dans la console.
        void Mesurer(float32 deltaTime);

        // Les sons : chargés au démarrage, joués d'après les événements de la logique.
        void ChargerSons();
        void Jouer(int32 numero, float32 volume);
        void JouerEvenements();
        void BasculerSon();

        // La sauvegarde : reprise au démarrage, enregistrement à la fin de chaque tour.
        void ReprendrePartie();
        void SauvegarderPartie();

        // Nouvelle partie et annonces.
        void NouvellePartie();
        void Annoncer(Annonce a);
        void AvancerAnnonce(float32 deltaTime);
        void DessinerAnnonce(nkentseu::nkgui::NkGuiDrawList &dl, float32 W, float32 H);

        Monde mMonde;

        Annonce mAnnonce = Annonce::Aucune;
        Annonce mSuivante = Annonce::Aucune;   // ex. : « BUT ! » puis « Mi-temps »
        float32 mTempsAnnonce = 0.0f;
        float32 mConfirme = 0.0f;              // secondes restantes pour confirmer « Nouvelle partie »
        float32 mNeufX = 0.0f;                 // bord gauche du bouton « Nouvelle partie »
        float32 mNeufL = 0.0f;

        // Mise à l'échelle du terrain, recalculée à chaque dessin (monde -> pixels).
        float32 mEch = 0.0f;
        float32 mOx = 0.0f;
        float32 mOy = 0.0f;

        // Le tour : l'équipe qui joue, et la partie en cours de mouvement ou non.
        bool mEnMouvement = false;
        float32 mAccu = 0.0f;   // temps réel accumulé, pour avancer à pas fixe

        // La visée en cours : capsule choisie et position du pointeur (unités du monde).
        bool mVise = false;
        int32 mSel = -1;
        float32 mCibleX = 0.0f;
        float32 mCibleY = 0.0f;

        // L'animation du halo : planche chargée au démarrage, temps réel cumulé.
        bool mHaloPret = false;
        float32 mTempsAnim = 0.0f;

        // Statistiques du temps d'image sur une fenêtre de 5 secondes.
        int32 mMesIgnorees = 0;     // les premières images (démarrage) ne comptent pas
        int32 mMesN = 0;
        float32 mMesSomme = 0.0f;
        float32 mMesPire = 0.0f;
        float32 mMesFenetre = 0.0f;

        // Les sons de Yann (5 bruitages), plus le sifflet et la fanfare et la musique ; le moteur audio vient du kit.
        audio::AudioSample mSons[7];
        audio::AudioSample mMusique;
        audio::AudioHandle mMusiqueHandle;
        bool mAudioPret = false;
        bool mAudioInitParNous = false;
        bool mSonCoupe = false;
        float32 mVolumeSon = 1.0f;

        // Le bouton « Son » : son rectangle en pixels, recalculé à chaque dessin.
        float32 mBtnX = 0.0f;
        float32 mBtnY = 0.0f;
        float32 mBtnL = 0.0f;
        float32 mBtnH = 0.0f;

        // L'écriture de la sauvegarde se fait dans un fil de travail (NKThreading).
        EcritureAsynchrone mEcriture;
    };

}
