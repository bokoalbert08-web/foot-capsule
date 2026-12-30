# Crédits

Tout ce que l'équipe n'a pas fait elle-même, avec sa source.

## Moteur et outils

- Kit Canvas du moteur Nkentseu, construit le 2026-10-13 07:59 avec
  Jenga 2.8.18, fourni dans le cadre du cours. Les en-têtes indiquent comme
  auteur TEUGUIA TADJUIDJE Rodolf / Rihen, licence « Proprietary - All Rights
  Reserved ». Il est utilisé tel quel et n'est pas recopié dans le dépôt.
- Jenga : système de construction utilisé dans le cours.
- Les fichiers .jenga du dépôt (foot-capsule.jenga, essai/Essai.jenga,
  tests/TestRegles.jenga) sont écrits à partir des modèles du cours
  (Games.jenga et Snake.jenga).

## Aide d'un outil : Claude (Anthropic)

Je suis débutant en programmation. Pour ce projet, j'utilise Claude, un
assistant d'intelligence artificielle d'Anthropic, qui me guide pas à pas dans
l'exécution de mes tâches : il m'explique quoi faire et pourquoi, me propose
des commandes, des brouillons de documents et du code, et relit ce que je lui
montre. Je lance moi-même les commandes, je compile, je teste, je corrige et
j'adapte ce qui doit l'être, puis je décide de ce qui entre dans le dépôt.

Fichiers rédigés à partir de propositions de Claude, puis relus et ajustés par
Albert :

- regles/Fixe.h, regles/Monde.h
- tests/test_fixe.cpp, tests/test_monde.cpp, tests/main.cpp,
  tests/lancer_tests.sh


Les prochains fichiers écrits avec cette aide seront ajoutés à cette liste au
fur et à mesure.

## Images, sons, police

Aucun pour l'instant.

## Ajouts de la semaine 2

- ecran/ (Theme.h, Jeu.h, Jeu.cpp, main.cpp, Jeu.jenga) : écrits avec l'aide de
  Claude (Anthropic), à partir des noms lus dans les en-têtes du kit.
- La structure d'un jeu (nkmain, NkCanvasGuiApp, OnDraw, la séparation entre
  logique et écran) a été apprise en lisant l'exemple NkDames du moteur
  (auteur : Rihen) et l'exercice Snake du cours. Leur code n'est pas recopié.

- ecran/Jeu.cpp et Jeu.h (visée à la souris, boucle à pas fixe, passage du tour) :
  écrits avec l'aide de Claude (Anthropic), puis essayés et ajustés par Albert.

- Le texte de l'écran (score, équipe qui joue) utilise la police DroidSans embarquée dans
  le moteur Nkentseu (NkFontEmbedded), sans fichier de police ajouté par l'équipe.
  Licence de la police : Apache 2 (d'après l'en-tête de NkFontEmbedded.h, dans le kit). Le code d'affichage a été écrit avec l'aide de Claude
  (Anthropic), puis essayé et ajusté par Albert.

- ressources/halo.png (planche de 8 images, anneau qui pulse) et le programme
  ressources/generer_halo.py qui la dessine : écrits avec l'aide de Claude
  (Anthropic). L'image est tracée par code, sans image extérieure ni licence
  tierce. Relue et placée dans le dépôt par Albert.

- ecran/Jeu.cpp et Jeu.h (chargement de la planche du halo avec NkImage, animation à
  12 images par seconde, dessin avec AddImage) : écrits avec l'aide de Claude
  (Anthropic), puis essayés et ajustés par Albert.

## Aide d'un outil : Antigravity / Gemini (Yann)

En semaine 2, Yann a utilisé l'assistant Antigravity (Gemini) pour diagnostiquer
l'incompatibilité entre le kit Canvas Windows (`libc++`) et MSYS2 (`libstdc++`),
compiler et exécuter `TestRegles` et `Jeu` sous WSL2 Ubuntu avec les bibliothèques
du moteur Nkentseu, et rédiger les ajouts de Yann dans `MESURES.md` et
`journal/25P913.md`. Toutes les compilations, exécutions et mesures de `logs/app.log`
ont été produites directement sur la machine de Yann.

- regles/Maths.h, regles/Monde.h (chocs), tests/test_maths.cpp et tests/test_collisions.cpp :
  écrits avec l'aide de Claude (Anthropic), puis essayés et ajustés par Albert.

## Ressources sonores (S3, Yann)

Les 6 fichiers audio (`WAV PCM 16 bits mono, 22 050 Hz`, total `398,4 Kio`) sont
synthétisés localement par le script `ressources/generer_sons.py` (bibliothèque
standard Python uniquement, graine fixe, écrit avec l'aide d'Antigravity / Gemini
puis exécuté et vérifié par Yann). Ils ne reprennent aucun fichier tiers et sont
placés sous licence CC0 (création originale de l'équipe pour le projet) :

- `ressources/musique.wav` (`8,00 s`, `352 844 octets`) : boucle musicale légère
  (4 mesures à 120 BPM).
- `ressources/choc_capsules.wav` (`0,10 s`, `4 454 octets`) : choc capsule contre
  capsule.
- `ressources/choc_ballon.wav` (`0,13 s`, `5 776 octets`) : choc capsule contre
  ballon.
- `ressources/choc_bord.wav` (`0,11 s`, `4 894 octets`) : rebond sur le bord du
  terrain.
- `ressources/but.wav` (`0,85 s`, `37 528 octets`) : sifflet court et accord de
  but.
- `ressources/interface.wav` (`0,05 s`, `2 468 octets`) : clic discret
  d'interface.

En semaine 3, Yann a également utilisé Antigravity (Gemini) pour concevoir et
vérifier `reseau/Message.h` (codage petit-boutiste par décalages de bits et somme
de contrôle FNV-1a 32 bits, sans bibliothèque standard) ainsi que
`tests/test_reseau.cpp`. Toutes les compilations et exécutions des tests en Debug
et Release ont été réalisées sur la machine de Yann.

- regles/Monde.h (buts, score, rengagement, victoire, fin des tours), tests/test_buts.cpp
  et ecran/Jeu.cpp (branchement du trait, des buts et de l'affichage du résultat) :
  écrits avec l'aide de Claude (Anthropic), puis lancés et vérifiés par Albert
  (tests en Debug et Release, essai dans la fenêtre).

- regles/Monde.h (événements des chocs, du bord et du but), tests/test_evenements.cpp,
  ecran/Jeu.h et ecran/Jeu.cpp (son) : branchement des sons de Yann avec NKAudio,
  musique en boucle et bouton « Son », écrits avec l'aide de Claude (Anthropic), puis
  lancés et vérifiés par Albert (tests en Debug et Release, essai dans la fenêtre).

- tests/test_copies.cpp (semaine 4) : écrit avec l'aide de Claude (Anthropic) ; la suite de
  12 tirs a été trouvée par un petit programme de recherche, puis lancée et vérifiée par
  Albert (tests en Debug et Release). MESURES.md (section sur les deux copies) : rédigée avec
  l'aide de Claude, chiffres relevés par Albert sur sa machine.

- regles/Sauvegarde.h et tests/test_sauvegarde.cpp (semaine 4) : écrits avec l'aide de Claude
  (Anthropic) à partir de FORMAT.md et de la décision 7, puis lancés et vérifiés par Albert
  (tests en Debug et Release). Le codage des octets vient de reseau/Message.h, écrit par Yann.

- ecran/Stockage.h, ecran/Stockage.cpp et les ajouts de sauvegarde dans ecran/Jeu.h et
  ecran/Jeu.cpp (semaine 4) : écrits avec l'aide de Claude (Anthropic), puis lancés et vérifiés
  par Albert (essai de fermeture brutale). La précision de DECISIONS.md et FORMAT.md : rédigée
  avec l'aide de Claude à partir de ce qu'Albert a vérifié.

- ecran/Stockage.h, ecran/Stockage.cpp (écriture dans un fil de travail) et les modifications
  de ecran/Jeu.h et ecran/Jeu.cpp (semaine 4) : écrits avec l'aide de Claude (Anthropic),
  testés avec un disque simulé lent et un détecteur de conflits entre fils, puis lancés et
  vérifiés par Albert dans le jeu. La précision de DECISIONS.md : rédigée avec l'aide de Claude.

- MESURES.md (section sur l'écriture de la sauvegarde dans un fil, semaine 4) : rédigée avec
  l'aide de Claude (Anthropic) ; les chiffres viennent du journal logs/app_*.log relevé par
  Albert sur sa machine.
- MESURES.md (sections de la semaine 4 : copies de la logique, fermeture brutale et reprise,
  coût de la sauvegarde) : rédigées avec l'aide de Claude (Anthropic) ; les chiffres viennent
  des journaux logs/app_*.log relevés par Albert sur sa machine.

- 29/12/2026, Claude (Anthropic) : mi-temps et changement de camps (regles/Monde.h, tests/test_mitemps.cpp, tests/main.cpp), annonces, bouton « Nouvelle partie » et apparence (ecran/Annonces.cpp, Jeu.cpp, Jeu.h, Theme.h), sons ressources/sifflet.wav et ressources/fanfare.wav produits par un script. À relire et essayer par Albert.

- journal/25p899.md (semaine 4) : préparé avec l'aide de Claude (Anthropic), puis relu par Albert.
  Cette déclaration manquait dans le commit b753413.
- 29/12/2026, Claude (Anthropic) : correction de l'état de la semaine 4 (ligne sur Yann dans
  journal/25p899.md, section de MESURES.md sur la reprise, chiffres tirés des journaux d'Albert).

- 30/12/2026, Antigravity / Gemini (Yann, semaine 5) : `regles/MeilleursScores.h`,
  `tests/test_meilleurs_scores.cpp`, ajout de `TestMeilleursScores` dans `tests/main.cpp`
  et description du type 3 dans `FORMAT.md` écrits avec l'aide d'Antigravity (Gemini),
  puis compilés et vérifiés par Yann en Debug et Release (`g++` et `clang++`).
