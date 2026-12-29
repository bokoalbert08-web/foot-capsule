#include "Jeu.h"
#include "Stockage.h"
#include "Theme.h"
#include "NKLogger/NkLog.h"
#include "NKCanvas/App/NkCanvasTexte.h"
#include "NKContainers/String/NkFormat.h"
#include "NKContainers/String/NkString.h"
#include "NKImage/Core/NkImage.h"

namespace foot {

    namespace {
        // Conversion pour dessiner seulement : on ne la renvoie JAMAIS à la logique.
        float32 VersDecimal(Fixe f) {
            return static_cast<float32>(f.raw) / 65536.0f;
        }

        // Racine carrée par la méthode de Newton (usage d'écran seulement).
        float32 Racine(float32 x) {
            if (x <= 0.0f) return 0.0f;
            float32 r = (x > 1.0f) ? x * 0.5f : 1.0f;
            for (int32 i = 0; i < 24; ++i) r = 0.5f * (r + x / r);
            return r;
        }

        // Durée d'un pas de simulation : 1/60 s, comme Monde::Dt().
        constexpr float32 kPasTemps = 1.0f / 60.0f;

        // Le halo : une planche de 8 images côte à côte, jouée à 12 images par seconde.
        constexpr uint32 kHaloTexId = 7001u;      // identifiant de l'image (jamais 0)
        constexpr int32 kHaloImages = 8;
        constexpr float32 kHaloCadence = 12.0f;   // images de l'animation par seconde

        // Les sons (fichiers de ressources/). Les numéros suivent l'ordre du tableau.
        enum NumeroSon { kSonBut = 0, kSonChocCapsules = 1, kSonChocBallon = 2, kSonChocBord = 3, kSonInterface = 4, kSonSifflet = 5, kSonFin = 6, kNbSons = 7 };
        constexpr const char *kFichiersSons[kNbSons] = {
            "ressources/but.wav", "ressources/choc_capsules.wav", "ressources/choc_ballon.wav",
            "ressources/choc_bord.wav", "ressources/interface.wav",
            "ressources/sifflet.wav", "ressources/fanfare.wav"};
        constexpr const char *kFichierMusique = "ressources/musique.wav";
        constexpr int32 kSeuilSon = 40;             // en dessous de 40 unités/s, un impact ne fait pas de bruit
        constexpr float32 kIntensiteMax = 600.0f;   // à 600 unités/s et plus, volume maximal
        constexpr float32 kVolumeMusique = 0.4f;
        constexpr int32 kToursParEquipe = 20;       // 40 tours en tout, 20 par mi-temps

        // Une partie neuve : 5 capsules par équipe, un ballon au centre, deux buts.
        Monde MondeNeuf() {
            Monde m;
            const int32 xs[5] = {120, 250, 250, 350, 350};
            const int32 ys[5] = {250, 130, 370, 200, 300};
            for (int32 i = 0; i < 5; ++i) m.AjouterCapsule(1 + i, 0, xs[i], ys[i]);
            for (int32 i = 0; i < 5; ++i) m.AjouterCapsule(6 + i, 1, 800 - xs[i], ys[i]);
            m.PlacerBallon(11, 400, 250);
            m.AjouterBut(12, 0, 0, 250);
            m.AjouterBut(13, 1, 800, 250);
            m.toursParEquipe = kToursParEquipe;
            return m;
        }
        static_assert(kNbSons == 7, "Jeu.h attend 7 bruitages");
    }

    Jeu::Jeu() {
        Config().title = "Foot Mboa";
        Config().width = 960;
        Config().height = 640;
        Config().clearColor = renderer::NkColor2D{kFond.r, kFond.g, kFond.b, 255};

        mMonde = MondeNeuf();
    }

    Jeu::~Jeu() {
        if (!mAudioPret) return;
        audio::AudioEngine &moteur = audio::AudioEngine::Instance();
        moteur.StopAll();
        for (int32 i = 0; i < kNbSons; ++i) {
            if (mSons[i].IsValid()) audio::AudioLoader::Free(mSons[i]);
        }
        if (mMusique.IsValid()) audio::AudioLoader::Free(mMusique);
        if (mAudioInitParNous) moteur.Shutdown();
    }

    // --- Le son : le moteur du kit, les fichiers de ressources/, la musique en boucle ---
    void Jeu::ChargerSons() {
        audio::AudioEngine &moteur = audio::AudioEngine::Instance();
        if (!moteur.IsInitialized()) {
            audio::AudioEngineConfig cfg;
            if (!moteur.Initialize(cfg)) {
                // Le jeu continue sans son : un son manquant ne doit pas empêcher de jouer.
                logger.Error("[son] le moteur audio n'a pas pu demarrer : jeu sans son");
                return;
            }
            mAudioInitParNous = true;
        }
        mAudioPret = true;
        moteur.SetMasterVolume(mSonCoupe ? 0.0f : mVolumeSon);

        int32 charges = 0;
        for (int32 i = 0; i < kNbSons; ++i) {
            mSons[i] = audio::AudioLoader::Load(kFichiersSons[i]);
            if (mSons[i].IsValid()) {
                ++charges;
            } else {
                logger.Error("[son] bruitage numero {0} non charge", i);
            }
        }

        mMusique = audio::AudioLoader::Load(kFichierMusique);
        if (mMusique.IsValid()) {
            audio::VoiceParams musique;
            musique.looping = true;
            musique.volume = kVolumeMusique;
            musique.bus = "Music";
            mMusiqueHandle = moteur.Play(mMusique, musique);
            ++charges;
        } else {
            logger.Error("[son] musique non chargee");
        }
        logger.Info("[son] {0} fichiers charges sur {1}", charges, kNbSons + 1);
    }

    void Jeu::Jouer(int32 numero, float32 volume) {
        if (!mAudioPret || mSonCoupe) return;
        if (numero < 0 || numero >= kNbSons || !mSons[numero].IsValid()) return;
        audio::VoiceParams params;
        params.volume = volume;
        audio::AudioEngine::Instance().Play(mSons[numero], params);
    }

    // La logique note ce qui se passe (Monde::evenements) ; l'écran en fait des sons, puis vide la liste.
    void Jeu::JouerEvenements() {
        for (int32 i = 0; i < mMonde.nbEvenements; ++i) {
            const Evenement &ev = mMonde.evenements[i];
            if (ev.type == TypeEvenement::But) {
                Jouer(kSonBut, 1.0f);
                Annoncer(Annonce::But);
                continue;
            }
            if (ev.intensite < kSeuilSon) continue;   // un impact très faible ne fait pas de bruit
            float32 volume = static_cast<float32>(ev.intensite) / kIntensiteMax;
            if (volume > 1.0f) volume = 1.0f;
            if (volume < 0.2f) volume = 0.2f;
            int32 numero = kSonChocBord;
            if (ev.type == TypeEvenement::ChocCapsules) numero = kSonChocCapsules;
            if (ev.type == TypeEvenement::ChocBallon) numero = kSonChocBallon;
            Jouer(numero, volume);
        }
        mMonde.ViderEvenements();
    }

    void Jeu::BasculerSon() {
        mSonCoupe = !mSonCoupe;
        if (mAudioPret) {
            audio::AudioEngine::Instance().SetMasterVolume(mSonCoupe ? 0.0f : mVolumeSon);
        }
        logger.Info("[son] coupure : {0}", mSonCoupe ? 1 : 0);
        if (!mSonCoupe) Jouer(kSonInterface, 0.6f);   // petit clic quand le son revient
    }

    // --- La sauvegarde : reprise au démarrage, enregistrement à la fin de chaque tour ---
    void Jeu::ReprendrePartie() {
        Monde reprise;
        if (!LirePartie(reprise)) {
            logger.Info("[sauvegarde] aucune partie a reprendre");
            return;
        }
        if (reprise.Terminee()) {
            EffacerPartie();   // une partie finie ne se reprend pas : on repart d'une partie neuve
            return;
        }
        mMonde = reprise;
        mEnMouvement = !mMonde.TousArretes();
        mAccu = 0.0f;
        logger.Info("[sauvegarde] partie reprise : etape {0}, score {1} - {2}", mMonde.etape, mMonde.score[0], mMonde.score[1]);
    }

    void Jeu::SauvegarderPartie() {
        if (mMonde.Terminee()) {
            mEcriture.Attendre();   // ne pas effacer les fichiers pendant qu'une écriture est en cours
            EffacerPartie();        // partie finie : rien à reprendre
            return;
        }
        // L'écriture se fait dans un fil : son résultat est lu ici, au tour suivant, dans le fil du jeu.
        if (mEcriture.ResultatPrecedent() < 0) logger.Error("[sauvegarde] l'ecriture precedente a echoue");
        if (mEcriture.Lancer(mMonde)) {
            logger.Info("[sauvegarde] ecriture lancee dans un fil : etape {0}", mMonde.etape);
        } else {
            logger.Info("[sauvegarde] ecriture precedente pas finie : etape {0} sautee", mMonde.etape);
        }
    }

    void Jeu::NouvellePartie() {
        mEcriture.Attendre();   // ne pas effacer les fichiers pendant une écriture
        EffacerPartie();
        mMonde = MondeNeuf();
        mEnMouvement = false;
        mAccu = 0.0f;
        mVise = false;
        mSel = -1;
        mConfirme = 0.0f;
        mAnnonce = Annonce::Aucune;
        mSuivante = Annonce::Aucune;
        Annoncer(Annonce::Debut);
    }

    // --- Au démarrage : on charge la planche du halo et on l'envoie à l'écran ---
    bool Jeu::OnGuiInit() {
        NkImage planche;
        if (planche.Load("ressources/halo.png", 4) && planche.IsValid()) {
            mHaloPret = TeleverserImage(kHaloTexId, planche.Pixels(), planche.Width(), planche.Height());
        }
        if (mHaloPret) {
            logger.Info("[halo] planche chargee : {0} x {1}", planche.Width(), planche.Height());
        } else {
            // Le jeu continue sans animation : un halo manquant ne doit pas l'empêcher de démarrer.
            logger.Error("[halo] ressources/halo.png n'a pas pu etre chargee : jeu sans animation");
        }
        ChargerSons();
        ReprendrePartie();
        if (mMonde.etape == 0) Annoncer(Annonce::Debut);   // pas d'annonce sur une partie reprise
        return true;
    }

    // --- La mesure : moyenne et pire cas du temps d'image, toutes les 5 secondes ---
    void Jeu::Mesurer(float32 deltaTime) {
        if (mMesIgnorees < 60) {   // on laisse passer le démarrage (chargement des polices)
            ++mMesIgnorees;
            return;
        }
        ++mMesN;
        mMesSomme += deltaTime;
        if (deltaTime > mMesPire) mMesPire = deltaTime;
        mMesFenetre += deltaTime;

        if (mMesFenetre >= 5.0f) {
            // En microsecondes, en entiers : plus simple à lire et à reporter dans MESURES.md.
            const int32 moyenneUs = static_cast<int32>(mMesSomme / static_cast<float32>(mMesN) * 1000000.0f);
            const int32 pireUs = static_cast<int32>(mMesPire * 1000000.0f);
            logger.Info("[mesure] {0} images en 5 s : moyenne {1} us, pire {2} us", mMesN, moyenneUs, pireUs);
            mMesN = 0;
            mMesSomme = 0.0f;
            mMesPire = 0.0f;
            mMesFenetre = 0.0f;
        }
    }

    // --- Le temps : la logique avance à pas fixe, quel que soit le rythme de l'écran ---
    void Jeu::OnTick(float32 deltaTime) {
        Mesurer(deltaTime);

        // L'animation suit le temps réel, pas le nombre d'images de l'écran :
        // sur un écran à 30 ou à 144 images par seconde, elle va au même rythme.
        mTempsAnim += deltaTime;
        const float32 dureeBoucle = static_cast<float32>(kHaloImages) / kHaloCadence;
        while (mTempsAnim >= dureeBoucle) mTempsAnim -= dureeBoucle;

        AvancerAnnonce(deltaTime);
        if (!mEnMouvement) {
            mAccu = 0.0f;
            return;
        }
        mAccu += deltaTime;
        if (mAccu > 0.25f) mAccu = 0.25f;   // après une pause, on ne rattrape pas tout d'un coup

        while (mAccu >= kPasTemps) {
            mMonde.Pas();
            JouerEvenements();
            mAccu -= kPasTemps;
            if (mMonde.TousArretes()) {
                mEnMouvement = false;
                mMonde.FinDuTour();   // compte le tour, passe le trait (ou rengagement après un but)
                if (mMonde.Terminee()) {
                    Annoncer(Annonce::Fin);
                } else if (mMonde.MiTempsAFaire()) {
                    mMonde.ChangerDeCamp();
                    Annoncer(Annonce::MiTemps);
                }
                SauvegarderPartie();
                mAccu = 0.0f;
                break;
            }
        }
    }

    // --- La visée : d'une position du pointeur à une pichenette entière ---
    bool Jeu::CalculerTir(int32 &vx, int32 &vy) const {
        if (mSel < 0 || mSel >= mMonde.nbCapsules) return false;
        const Capsule &c = mMonde.capsules[mSel];

        // On tire en arrière : la capsule part à l'opposé du pointeur.
        float32 dx = VersDecimal(c.pos.x) - mCibleX;
        float32 dy = VersDecimal(c.pos.y) - mCibleY;
        const float32 d = Racine(dx * dx + dy * dy);
        if (d < kTirMin) return false;

        if (d > kTirMax) {
            const float32 r = kTirMax / d;
            dx *= r;
            dy *= r;
        }
        // Dernière conversion décimal -> entier : à partir d'ici, tout est entier.
        vx = static_cast<int32>(dx * kPuissance);
        vy = static_cast<int32>(dy * kPuissance);
        return true;
    }

    bool Jeu::OnPointer(const NkPointer &p) {
        // Le bouton « Son » répond à tout moment, même pendant le mouvement ou après la fin de partie.
        if (p.phase == NkPointerPhase::NK_POINTER_DOWN && mBtnL > 0.0f &&
            p.x >= mBtnX && p.x <= mBtnX + mBtnL && p.y >= mBtnY && p.y <= mBtnY + mBtnH) {
            BasculerSon();
            return true;
        }

        // « Nouvelle partie » : deux clics, pour ne pas effacer un match par erreur.
        if (p.phase == NkPointerPhase::NK_POINTER_DOWN && mNeufL > 0.0f &&
            p.x >= mNeufX && p.x <= mNeufX + mNeufL && p.y >= mBtnY && p.y <= mBtnY + mBtnH) {
            if (mConfirme > 0.0f) NouvellePartie();
            else mConfirme = 3.0f;
            return true;
        }

        if (mAnnonce != Annonce::Aucune) return false;   // on ne joue pas pendant une annonce

        if (mEch <= 0.0f || mEnMouvement || mMonde.Terminee()) return false;   // rien à viser avant le premier dessin ni pendant le mouvement

        // Pixels de la fenêtre -> unités du monde.
        const float32 wx = (p.x - mOx) / mEch;
        const float32 wy = (p.y - mOy) / mEch;

        switch (p.phase) {
            case NkPointerPhase::NK_POINTER_DOWN: {
                for (int32 i = 0; i < mMonde.nbCapsules; ++i) {
                    const Capsule &c = mMonde.capsules[i];
                    if (c.equipe != mMonde.trait) continue;   // on ne joue que ses propres capsules
                    const float32 dx = wx - VersDecimal(c.pos.x);
                    const float32 dy = wy - VersDecimal(c.pos.y);
                    if (dx * dx + dy * dy <= kRayonPrise * kRayonPrise) {
                        mSel = i;
                        mVise = true;
                        mCibleX = wx;
                        mCibleY = wy;
                        return true;
                    }
                }
                return false;
            }
            case NkPointerPhase::NK_POINTER_MOVE:
                if (!mVise) return false;
                mCibleX = wx;
                mCibleY = wy;
                return true;
            case NkPointerPhase::NK_POINTER_UP: {
                if (!mVise) return false;
                mCibleX = wx;
                mCibleY = wy;
                int32 vx = 0;
                int32 vy = 0;
                if (CalculerTir(vx, vy)) {
                    mMonde.Pichenette(mSel, vx, vy);   // la seule entrée du joueur
                    mEnMouvement = true;
                    mAccu = 0.0f;
                }
                mVise = false;
                mSel = -1;
                return true;
            }
            case NkPointerPhase::NK_POINTER_CANCEL:
                mVise = false;
                mSel = -1;
                return true;
            default:
                return false;
        }
    }

    void Jeu::OnDraw(nkgui::NkGuiDrawList &dl) {
        const renderer::NkLayoutInfo &lay = Layout();
        const float32 W = static_cast<float32>(lay.width);
        const float32 H = static_cast<float32>(lay.height);

        // Le terrain du monde (800 x 500) est mis à l'échelle pour tenir dans la fenêtre.
        const float32 lm = VersDecimal(mMonde.largeur);
        const float32 hm = VersDecimal(mMonde.hauteur);
        const float32 marge = 40.0f;
        float32 e = (W - 2.0f * marge) / lm;
        const float32 e2 = (H - 2.0f * marge) / hm;
        if (e2 < e) e = e2;
        const float32 ox = (W - lm * e) * 0.5f;
        const float32 oy = (H - hm * e) * 0.5f;

        // On garde l'échelle : OnPointer en a besoin pour convertir les pixels en unités du monde.
        mEch = e;
        mOx = ox;
        mOy = oy;

        dl.AddRectFilled(nkgui::NkRect{0.0f, 0.0f, W, H}, kFond);

        // Terrain, ligne médiane, rond central, contour.
        const nkgui::NkRect terrain{ox, oy, lm * e, hm * e};
        dl.AddRectFilled(terrain, kTerrain);
        for (int32 i = 1; i < 10; i += 2) {   // bandes de pelouse tondue
            dl.AddRectFilled(nkgui::NkRect{ox + lm * e * 0.1f * static_cast<float32>(i), oy, lm * e * 0.1f, hm * e}, kPelouseClaire);
        }
        dl.AddRectFilled(nkgui::NkRect{ox + lm * e * 0.5f - 1.5f, oy, 3.0f, hm * e}, kLigne);
        dl.AddCircle(nkgui::NkVec2(ox + lm * e * 0.5f, oy + hm * e * 0.5f), 60.0f * e, kLigne, 3.0f);
        dl.AddRect(terrain, kLigne, 3.0f);

        // Point central, puis, pour chaque côté : surface de réparation,
        // surface de but et point de penalty. `sens` vaut +1 à gauche et -1 à droite.
        const float32 ym = oy + hm * e * 0.5f;
        dl.AddCircleFilled(nkgui::NkVec2(ox + lm * e * 0.5f, ym), kRayonPoint * e, kLigne);

        for (int32 cote = 0; cote < 2; ++cote) {
            const float32 sens = (cote == 0) ? 1.0f : -1.0f;
            const float32 xLigne = (cote == 0) ? ox : ox + lm * e;

            const float32 pr = kProfondeurReparation * e;
            const float32 lr = kLargeurReparation * e;
            const float32 xr = (sens > 0.0f) ? xLigne : xLigne - pr;
            dl.AddRect(nkgui::NkRect{xr, ym - lr * 0.5f, pr, lr}, kLigne, 3.0f);

            const float32 pb = kProfondeurSurfaceBut * e;
            const float32 lb = kLargeurSurfaceBut * e;
            const float32 xb = (sens > 0.0f) ? xLigne : xLigne - pb;
            dl.AddRect(nkgui::NkRect{xb, ym - lb * 0.5f, pb, lb}, kLigne, 3.0f);

            dl.AddCircleFilled(nkgui::NkVec2(xLigne + sens * kDistancePenalty * e, ym), kRayonPoint * e, kLigne);
        }

        // Les deux buts, sur les bords gauche et droit.
        const float32 hb = 2.0f * VersDecimal(Monde::DemiOuvertureBut()) * e;   // même ouverture que la logique
        const float32 yb = oy + (hm * e - hb) * 0.5f;
        dl.AddRectFilled(nkgui::NkRect{ox - 14.0f, yb, 14.0f, hb},
                         mMonde.buts[0].equipe == 0 ? kEquipe0 : kEquipe1);   // couleur du défenseur
        dl.AddRectFilled(nkgui::NkRect{ox + lm * e, yb, 14.0f, hb}, mMonde.buts[1].equipe == 0 ? kEquipe0 : kEquipe1);

        // Le bandeau du tour : il prend la couleur de l'équipe qui joue.
        dl.AddRectFilled(nkgui::NkRect{ox, oy - 22.0f, lm * e, 10.0f}, mMonde.trait == 0 ? kEquipe0 : kEquipe1);

        // Le texte, sous le terrain : l'équipe qui joue à gauche, le score au centre.
        nkgui::NkGuiFont *police = FontBody();
        const float32 yTexte = oy + hm * e + 10.0f;
        const NkString score = NkPrintf("Bleu %d - %d Rouge", mMonde.score[0], mMonde.score[1]);
        const float32 largeur = renderer::NkTexteLargeur(police, score.CStr());
        renderer::NkTexte(dl, police, ox + (lm * e - largeur) * 0.5f, yTexte, score.CStr(), kLigne);
        renderer::NkTexte(dl, police, ox, yTexte,
                          mMonde.trait == 0 ? "Tour : équipe bleue" : "Tour : équipe rouge",
                          mMonde.trait == 0 ? kEquipe0 : kEquipe1);

        // Les tours joués, à droite ; puis le résultat quand la partie est finie.
        const NkString tours = NkPrintf("%s  |  Tours %d - %d sur %d", mMonde.SecondeMiTemps() ? "2e mi-temps" : "1re mi-temps", mMonde.toursJoues[0], mMonde.toursJoues[1], mMonde.toursParEquipe);
        const float32 largeurTours = renderer::NkTexteLargeur(police, tours.CStr());
        renderer::NkTexte(dl, police, ox + lm * e - largeurTours, yTexte, tours.CStr(), kLigne);

        if (mMonde.Terminee() && mAnnonce == Annonce::Aucune) {
            const char *message = "Match nul";
            if (mMonde.resultat == Resultat::Victoire0) message = "Victoire de l'équipe bleue !";
            if (mMonde.resultat == Resultat::Victoire1) message = "Victoire de l'équipe rouge !";
            const float32 lMsg = renderer::NkTexteLargeur(police, message);
            const float32 xMsg = ox + (lm * e - lMsg) * 0.5f;
            const float32 yMsg = oy + hm * e * 0.5f - 40.0f;
            dl.AddRectFilled(nkgui::NkRect{xMsg - 14.0f, yMsg - 8.0f, lMsg + 28.0f, 40.0f}, kFond);
            renderer::NkTexte(dl, police, xMsg, yMsg, message, kLigne);
        }

        // Le bouton « Son », en haut à droite : un clic coupe ou remet le son.
        mBtnL = 120.0f;
        mBtnH = 22.0f;
        mBtnX = ox + lm * e - mBtnL;
        mBtnY = 2.0f;
        dl.AddRectFilled(nkgui::NkRect{mBtnX, mBtnY, mBtnL, mBtnH}, kTerrain);
        dl.AddRect(nkgui::NkRect{mBtnX, mBtnY, mBtnL, mBtnH}, kLigne, 2.0f);
        renderer::NkTexte(dl, police, mBtnX + 10.0f, mBtnY + 1.0f,
                          !mAudioPret ? "Son : absent" : (mSonCoupe ? "Son : coupé" : "Son : oui"), kLigne);

        // Le halo pulse autour des capsules de l'équipe qui joue, tant que rien ne bouge.
        if (mHaloPret && !mEnMouvement && mAnnonce == Annonce::Aucune) {
            int32 image = static_cast<int32>(mTempsAnim * kHaloCadence);
            if (image < 0) image = 0;
            if (image >= kHaloImages) image = kHaloImages - 1;
            const float32 u0 = static_cast<float32>(image) / static_cast<float32>(kHaloImages);
            const float32 u1 = static_cast<float32>(image + 1) / static_cast<float32>(kHaloImages);
            const float32 cote = kRayonCapsule * e * 3.4f;   // l'anneau de l'image fait environ un tiers de sa largeur
            for (int32 i = 0; i < mMonde.nbCapsules; ++i) {
                const Capsule &c = mMonde.capsules[i];
                if (c.equipe != mMonde.trait) continue;
                const float32 cx = ox + VersDecimal(c.pos.x) * e;
                const float32 cy = oy + VersDecimal(c.pos.y) * e;
                dl.AddImage(kHaloTexId, nkgui::NkRect{cx - cote * 0.5f, cy - cote * 0.5f, cote, cote},
                            nkgui::NkVec2(u0, 0.0f), nkgui::NkVec2(u1, 1.0f), nkgui::NkColor(255, 255, 255, 255));
            }
        }

        // Les capsules : leur position vient du Monde.
        for (int32 i = 0; i < mMonde.nbCapsules; ++i) {
            const Capsule &c = mMonde.capsules[i];
            const nkgui::NkVec2 centre(ox + VersDecimal(c.pos.x) * e, oy + VersDecimal(c.pos.y) * e);
            const float32 r = kRayonCapsule * e;
            dl.AddCircleFilled(nkgui::NkVec2(centre.x + 3.0f * e, centre.y + 4.0f * e), r, kOmbre);
            dl.AddCircleFilled(centre, r, c.equipe == 0 ? kEquipe0 : kEquipe1);
            dl.AddCircle(centre, r, kContour, 2.0f);
            dl.AddCircle(centre, r * 0.65f, kReflet, 2.0f);
        }

        // Le ballon.
        const nkgui::NkVec2 cb(ox + VersDecimal(mMonde.ballon.pos.x) * e, oy + VersDecimal(mMonde.ballon.pos.y) * e);
        dl.AddCircleFilled(nkgui::NkVec2(cb.x + 2.0f * e, cb.y + 3.0f * e), kRayonBallon * e, kOmbre);
        dl.AddCircleFilled(cb, kRayonBallon * e, kBallon);
        dl.AddCircleFilled(cb, kRayonBallon * e * 0.35f, kContour);
        dl.AddCircle(cb, kRayonBallon * e, kContour, 2.0f);

        // La visée : anneau sur la capsule choisie, trait vers le pointeur, flèche du tir.
        if (mVise && mSel >= 0 && mSel < mMonde.nbCapsules) {
            const Capsule &c = mMonde.capsules[mSel];
            const nkgui::NkVec2 centre(ox + VersDecimal(c.pos.x) * e, oy + VersDecimal(c.pos.y) * e);
            dl.AddCircle(centre, kRayonCapsule * e * 1.35f, kSelection, 3.0f);
            dl.AddLine(centre, nkgui::NkVec2(ox + mCibleX * e, oy + mCibleY * e), kTraitTir, 2.0f);

            int32 vx = 0;
            int32 vy = 0;
            if (CalculerTir(vx, vy)) {
                const float32 fx = static_cast<float32>(vx) / kPuissance;
                const float32 fy = static_cast<float32>(vy) / kPuissance;
                dl.AddLine(centre, nkgui::NkVec2(centre.x + fx * e, centre.y + fy * e), kFleche, 4.0f);
            }
        }

        // Le bouton « Nouvelle partie », à gauche du bouton « Son ».
        mNeufL = 190.0f;
        mNeufX = mBtnX - mNeufL - 10.0f;
        dl.AddRectFilled(nkgui::NkRect{mNeufX, mBtnY, mNeufL, mBtnH}, mConfirme > 0.0f ? kEquipe1 : kTerrain);
        dl.AddRect(nkgui::NkRect{mNeufX, mBtnY, mNeufL, mBtnH}, kLigne, 2.0f);
        renderer::NkTexte(dl, police, mNeufX + 10.0f, mBtnY + 1.0f,
                          mConfirme > 0.0f ? "Confirmer ?" : "Nouvelle partie", kLigne);

        DessinerAnnonce(dl, W, H);   // toujours en dernier : par-dessus le jeu
    }

}
