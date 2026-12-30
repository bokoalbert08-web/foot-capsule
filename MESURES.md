# Mesures

Chaque chiffre est suivi de sa machine, sa méthode et sa date.

## Machine d'Albert

- Windows 64 bits, processeur 11th Gen Intel Core i3-1115G4 à 3,00 GHz,
  7,7 Go de mémoire.
- Jenga 2.8.1, compilateur clang-mingw.
- Kit Canvas construit le 2026-10-13 07:59 (Jenga 2.8.18).

## Mesures de la semaine 1

| Mesure | Valeur | Méthode | Date |
|---|---|---|---|
| Construction du projet Essai (Debug) | 0,76 s | durée affichée par jenga build | 3 décembre 2026 |
| Construction de TestRegles, 1 fichier (Debug) | 1,59 s | durée affichée par jenga build | 4 au 5 décembre 2026 |
| Construction de TestRegles, 3 fichiers (Debug) | 0,31 s | durée affichée par jenga build | 5 décembre 2026 |
| Construction de TestRegles, 3 fichiers (Release) | 0,45 s | durée affichée par jenga build | 5 décembre 2026 |
| Lancement des tests (Debug et Release) | 0,03 s à 0,04 s | fin d'exécution affichée par jenga run | 5 décembre 2026 |

Empreinte de référence du test de 10 pas : 10156696426444525261, identique en
Debug et en Release sur la machine d'Albert.

## Machine de Yann

- Hote : Windows 11 Famille 64 bits, processeur Intel Core i7-1065G7 a 1,30 GHz
  (4 coeurs, 8 threads), 15,8 Go de memoire, Intel Iris Plus Graphics (1920 x
  1080 a 60 Hz).
- Environnement de travail : WSL2 Ubuntu 22.04.5 LTS (noyau Linux 6.6.87.2-microsoft-standard-WSL2,
  7,6 Go de memoire alloues, WSLg actif).
- Jenga 2.9.0, compilateurs g++ 11.4.0 et clang++ 14.0.0 sous Ubuntu, kit
  Canvas Windows du 2026-10-13 07:59 (Jenga 2.8.18) et bibliotheques Linux du
  moteur Nkentseu (commit 039421b1, 2026-10-15).
- Etat du depot mesure : commit 0d567db (2026-12-12). Date des mesures : 13 decembre 2026.

### Essai de construction Windows et tests de regles/ (Yann, semaine 2)

Sous Windows avec Jenga 2.9.0 et MSYS2 ucrt64 (`clang++`), `jenga build --config Debug --target TestRegles`
refuse la construction avant l'edition de liens (2,46 s en Debug, 0,01 s en Release) :
le kit Canvas Windows est compile avec `libc++` (NKCode / llvm-mingw), tandis que
MSYS2 ucrt64 lie `libstdc++`. NKCode n'etant pas installe sur la machine, la
verification des tests et de la fenetre a ete faite sous WSL2 Ubuntu.

| Mesure | Valeur | Methode | Date |
|---|---|---|---|
| Construction de TestRegles (g++ 11.4.0, `-std=c++17 -Wall -g -O0`) | 2,25 s | `/usr/bin/time` sous Ubuntu WSL2 | 13 decembre 2026 |
| Execution de TestRegles (Debug g++) | 0,00 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 13 decembre 2026 |
| Construction de TestRegles (g++ 11.4.0, `-std=c++17 -Wall -O2 -DNDEBUG`) | 1,53 s | `/usr/bin/time` sous Ubuntu WSL2 | 13 decembre 2026 |
| Execution de TestRegles (Release g++) | 0,00 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 13 decembre 2026 |
| Construction de TestRegles (clang++ 14.0.0, `-std=c++17 -Wall -O2 -DNDEBUG`) | 2,72 s | `/usr/bin/time` sous Ubuntu WSL2 | 13 decembre 2026 |
| Execution de TestRegles (Release clang++) | 0,00 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 13 decembre 2026 |
| Construction de la fenetre Jeu (clang++ 14.0.0, Debug-Linux Nkentseu 039421b1) | 6,15 s | `time` sous Ubuntu WSL2 | 13 decembre 2026 |

Determinisme entre deux processeurs : les trois executions de TestRegles sur
l'Intel Core i7-1065G7 (Ubuntu Linux, g++ et clang++) rendent le code de sortie 0
sans avertissement. L'empreinte de reference actuelle dans `tests/test_monde.cpp`
(`2655879140268047213`, mise a jour en S2 avec l'ajout du score dans `Empreinte()`)
est identique sur le processeur d'Albert (Core i3-1115G4 sous Windows) et sur
celui de Yann (Core i7-1065G7 sous Linux).

### Temps d'image sur la machine de Yann (semaine 2)

Methode : meme instrumentation dans `ecran/Jeu.cpp` (cumul de `deltaTime` sur des
fenetres de 5 s apres 60 images ignorees, ecrit dans `logs/app.log`). Fenetre de
960 x 640 sous WSLg, backend OpenGL 4.5 (rendu logiciel Mesa `llvmpipe`, LLVM 15.0.7),
planche `ressources/halo.png` chargee (`768 x 96`), police embarquee `DroidSans`
chargee (`723` glyphes). Machine : Intel Core i7-1065G7, WSL2 Ubuntu (7,6 Go).
Date : 13 decembre 2026.

| Serie | Situation | Fenetres de 5 s | Moyenne (des 5 s) | Pire cas |
|---|---|---|---|---|
| Debug Linux WSLg n°1 | fenetre ouverte, sans toucher (1 466 images en 30 s) | 6 | 17 844 a 24 526 us (20 814 us en moyenne) | 66 186 us |

Detail des 6 fenetres mesurees dans `logs/app.log` :
- 281 images : moyenne 17 844 us, pire 34 884 us
- 280 images : moyenne 17 871 us, pire 43 945 us
- 236 images : moyenne 21 199 us, pire 41 276 us
- 204 images : moyenne 24 526 us, pire 66 186 us
- 210 images : moyenne 23 814 us, pire 57 396 us
- 255 images : moyenne 19 629 us, pire 41 997 us

Lecture : sous WSLg en rendu logiciel `llvmpipe` (Debug), la cadence tourne autour
de 48 images par seconde (20,8 ms en moyenne), contre 60 images par seconde chez
Albert sous DirectX 11 materiel. Le ralentissement et les pics jusqu'a 66,2 ms
s'expliquent par la rasterisation CPU sous `llvmpipe` et la configuration Debug
des bibliotheques du moteur. Limite : ces chiffres ne mesurent pas encore une
execution native Windows avec acceleration materielle (a mesurer apres installation
de NKCode ou d'une chaine `clang-mingw` avec `libc++`).

## Construction de la fenêtre (semaine 2)

| Mesure | Valeur | Méthode | Date |
|---|---|---|---|
| Construction du projet Jeu, première fois (Debug, Jenga 2.11.0) | 17,07 s | durée affichée par jenga build | 8 décembre 2026 |

## Temps d'image (semaine 2)

Méthode : le jeu cumule la durée entre deux images (deltaTime reçu par OnTick)
pendant 5 secondes, après avoir ignoré les 60 premières images, puis écrit le
nombre d'images, la moyenne et le pire cas dans le journal logs/app.log.
Fenêtre de 960 x 640, DirectX 11, écran synchronisé à 60 Hz.
Machine : Intel Core i3-1115G4, 7,7 Go de mémoire. Date : 9 décembre 2026.

| Série | Situation | Fenêtres de 5 s | Moyenne (des 5 s) | Pire cas |
|---|---|---|---|---|
| Debug n°1 | fenêtre ouverte, sans toucher | 10 | 16 696 à 16 954 us (16 877 us en moyenne) | 18 259 us |
| Debug n°2 | avec interaction (souris, pichenette) | 7 | 18 238 à 30 596 us (27 538 us en moyenne) | 45 285 us |
| Release n°1 | première exécution en Release | 10 | 16 607 à 16 796 us (16 735 us en moyenne) | 35 926 us (une image), sinon 20 717 us |
| Release n°2 | quatre phases de 15 s : immobile, souris, visée, pichenette | 11 | 16 672 à 16 881 us (16 782 us en moyenne) | 29 629 us (une image), sinon 18 191 us |

Lecture : en Release, le jeu reste à environ 60 images par seconde (16,7 ms),
y compris avec interaction. En Debug avec interaction, le rythme tombe à environ
36 images par seconde (27,5 ms en moyenne). Cause non établie : à étudier en
semaine 3. Les horaires des quatre phases du Release n°2 n'ont pas été notés, donc
on ne peut pas attribuer chaque fenêtre à une phase.

Limites : cette mesure donne l'intervalle entre deux images, pas le temps de
calcul et de dessin. La synchronisation verticale ramène la moyenne vers 16,7 ms
tant que le jeu tient la cadence.

## Temps d'image, soirée du 9 décembre (ajout de la semaine 3)

Même méthode que ci-dessus (journal logs/app.log, fenêtres de 5 s, 60 premières
images ignorées). Machine : Intel Core i3-1115G4, 7,7 Go, Windows, DirectX 11.
Date : 9 décembre 2026, deux sessions du soir relevées dans les fichiers
logs/app_2026-12-09_223608_14204.log et logs/app_2026-12-09_224619_12184.log.

| Session | Fenêtres de 5 s | Moyenne (des 5 s) | Pire cas |
|---|---|---|---|
| 22 h 36 (configuration non notée sur le moment) | 7 | 16 733 à 16 811 us (16 779 us en moyenne) | 18 295 us |
| 22 h 46, Debug | 6 | 16 778 à 25 296 us (20 115 us en moyenne) | 53 010 us |

Lecture : la session de 22 h 36 reste stable, à 60 images par seconde. Dans celle de
22 h 46, les trois premières fenêtres sont normales (16 810 us en moyenne), puis la
cadence tombe à 244, 198 et 205 images pour 5 s (23 420 us en moyenne sur ces trois
fenêtres), avec un pire cas de 53 010 us. La première fenêtre de cette session a
aussi une image à 30 138 us.

Limites : l'action faite pendant la dégradation n'a pas été notée, donc la cause
reste non établie. Hypothèses non mesurées : coût du dessin de la visée, de la
logique ou de la souris en Debug. À mesurer séparément (durée de OnTick et de
OnDraw) quand la partie complète sera en place.

## Déterminisme : empreinte de référence (semaine 3)

Le test de 10 pas (tests/test_monde.cpp) compare l'empreinte de l'état à une valeur
de référence. La référence est passée de 2655879140268047213 à 15425231169446512593
le 19 décembre 2026, parce que l'empreinte contient maintenant aussi le trait, les
tours joués, l'équipe qui vient d'encaisser et le résultat de la partie.

| Machine | Chaîne de compilation | Résultat du test | Date |
|---|---|---|---|
| Albert : Intel Core i3-1115G4, Windows | clang-mingw, Debug puis Release (./tests/lancer_tests.sh) | OK (code de sortie 0) dans les deux | 19 décembre 2026 |
| Yann : Intel Core i7-1065G7, Ubuntu (WSL2) | g++ 11.4.0 et clang++ 14.0.0, Debug et Release | OK (code de sortie 0) dans les 4 configurations sur main (944d065) | 30 décembre 2026 |

Limites : les deux processeurs sont de la famille x86-64 ; le test prouve donc
l'accord entre ces machines, pas encore avec un autre type de processeur.

## Temps d'image avec le son actif, série globale du 20 décembre (semaine 3)

Même méthode que ci-dessus (journal logs/app.log, fenêtres de 5 s, 60 premières images
ignorées). Machine : Intel Core i3-1115G4, 7,7 Go, Windows, DirectX 11, écran à 60 Hz.
Date : 20 décembre 2026, de 17 h 00 à 17 h 02, relevée dans
logs/app_2026-12-20_165957_15564.log. Le son était actif : la ligne « [son] 6 fichiers
charges sur 6 » apparaît à 16 h 59 min 58 s.

| Série | Fenêtres de 5 s | Moyenne (des 5 s) | Pire cas |
|---|---|---|---|
| Son actif, série globale (configuration non notée sur le moment) | 31 (155 s, 9 280 images) | 16 603 à 16 850 us (16 732 us en moyenne), soit 297 à 302 images par fenêtre | 50 141 us (une image) ; médiane des pires cas : 18 106 us |

Images lentes : 6 fenêtres sur 31 contiennent une image isolée au-dessus de 20 ms :
50 141 us (17 h 00 min 09 s), 30 359 us (17 h 00 min 19 s), 27 724 us (17 h 01 min 04 s),
25 102 us (17 h 00 min 04 s), 21 101 us (17 h 01 min 09 s) et 20 697 us (17 h 02 min 29 s).

Lecture : pendant les 155 secondes, avec le son actif, le jeu reste à environ 60 images
par seconde et aucune fenêtre ne montre de baisse prolongée de la cadence. Les images
lentes sont isolées et n'ont pas d'effet visible sur la moyenne de leur fenêtre. À titre
indicatif, la moyenne (16 732 us) est proche de celle du Release n°2 (16 782 us), mais
les deux séries ne sont pas strictement comparables puisque la configuration de celle-ci
n'a pas été notée.

Limites : la configuration (Debug ou Release), l'alimentation de l'ordinateur et les
actions faites pendant la mesure n'ont pas été notées sur le moment, donc on ne peut pas
attribuer les images lentes à un son, à un but, au démarrage ou à autre chose. Le son
n'est pas comparé au son coupé : son coût n'est donc pas isolé. À refaire en semaine 4
avec trois phases chronométrées (immobile, jeu avec son, jeu sans son), en notant l'heure
de chaque phase, la configuration et l'alimentation.

## Temps d'image avec le son actif, série globale du 20 décembre (semaine 3)

Même méthode que ci-dessus (journal logs/app.log, fenêtres de 5 s, 60 premières images
ignorées). Machine : Intel Core i3-1115G4, 7,7 Go, Windows, DirectX 11, écran à 60 Hz.
Date : 20 décembre 2026, de 17 h 00 à 17 h 02, relevée dans
logs/app_2026-12-20_165957_15564.log. Le son était actif : la ligne « [son] 6 fichiers
charges sur 6 » apparaît à 16 h 59 min 58 s.

| Série | Fenêtres de 5 s | Moyenne (des 5 s) | Pire cas |
|---|---|---|---|
| Son actif, série globale (configuration non notée sur le moment) | 31 (155 s, 9 280 images) | 16 603 à 16 850 us (16 732 us en moyenne), soit 297 à 302 images par fenêtre | 50 141 us (une image) ; médiane des pires cas : 18 106 us |

Images lentes : 6 fenêtres sur 31 contiennent une image isolée au-dessus de 20 ms :
50 141 us (17 h 00 min 09 s), 30 359 us (17 h 00 min 19 s), 27 724 us (17 h 01 min 04 s),
25 102 us (17 h 00 min 04 s), 21 101 us (17 h 01 min 09 s) et 20 697 us (17 h 02 min 29 s).

Lecture : pendant les 155 secondes, avec le son actif, le jeu reste à environ 60 images
par seconde et aucune fenêtre ne montre de baisse prolongée de la cadence. Les images
lentes sont isolées et n'ont pas d'effet visible sur la moyenne de leur fenêtre. À titre
indicatif, la moyenne (16 732 us) est proche de celle du Release n°2 (16 782 us), mais
les deux séries ne sont pas strictement comparables puisque la configuration de celle-ci
n'a pas été notée.

Limites : la configuration (Debug ou Release), l'alimentation de l'ordinateur et les
actions faites pendant la mesure n'ont pas été notées sur le moment, donc on ne peut pas
attribuer les images lentes à un son, à un but, au démarrage ou à autre chose. Le son
n'est pas comparé au son coupé : son coût n'est donc pas isolé. À refaire en semaine 4
avec trois phases chronométrées (immobile, jeu avec son, jeu sans son), en notant l'heure
de chaque phase, la configuration et l'alimentation.

## Deux copies de la logique : empreinte de référence gardée (semaine 4)

Le test tests/test_copies.cpp joue 12 tirs sur deux copies de Monde construites séparément,
avec les mêmes entrées (même position de départ que le jeu, tirs de 750 unités par seconde
au plus). Il compare l'empreinte avant le tir, après chaque pas et après la fin de chaque
tour. Le scénario fait jouer des chocs capsule/capsule, des chocs capsule/ballon, des
rebonds sur les bords, un but (au 8e tir) et 12 tours ; le test vérifie qu'il contient bien
tout cela.

Empreinte de référence gardée : **5766137111498823020** (état après les 12 tirs, 2 894 pas).
Je garde celle-ci comme référence principale parce qu'elle passe par tout ce que la logique
sait faire. Le test de 10 pas (15425231169446512593, tests/test_monde.cpp) reste comme test
rapide de première vérification.

| Machine | Chaîne de compilation | Résultat du test | Date |
|---|---|---|---|
| Albert : Intel Core i3-1115G4, Windows | clang-mingw, Debug puis Release (./tests/lancer_tests.sh) | OK (code de sortie 0) dans les deux | 21 décembre 2026 |
| Yann : Intel Core i7-1065G7, Ubuntu (WSL2) | g++ 11.4.0 et clang++ 14.0.0, Debug et Release | OK (code de sortie 0) dans les 4 configurations sur main (944d065) | 30 décembre 2026 |

Limites : les deux processeurs sont de la famille x86-64 ; le test prouve l'accord entre ces
machines, pas encore avec un autre type de processeur. Un but remet tout à la position de
départ : la fin de la partie ne dépend donc plus de ce qui s'est passé avant le but, ce
qui explique que le test de sensibilité change le dernier tir et non le premier.

## Écriture de la sauvegarde dans un fil de travail (semaine 4)

Machine : Intel Core i3-1115G4, 7,7 Go, Windows, DirectX 11. Configuration : Debug, lancé avec
jenga11 run Jeu. Date : 26 décembre 2026, de 12 h 26 à 12 h 27 (journal logs/app_*.log).
Méthode : une partie jouée, avec le temps d'image relevé par fenêtres de 5 s (60 premières
images ignorées) et les lignes « [sauvegarde] » du même journal.

| Relevé | Valeur |
|---|---|
| Écritures lancées dans un fil | 6 (étapes 281, 547, 598, 865, 913, 1182) |
| Écritures échouées ou sautées | 0 et 0 |
| Fenêtres de 5 s | 9 |
| Moyenne (des 5 s) | 16 729 à 16 864 us (16 786 us en moyenne) |
| Pire cas, toutes fenêtres | 17 899 à 18 277 us |
| Pire cas, 5 fenêtres contenant un lancement d'écriture | 17 936 à 18 241 us |
| Fichiers après la partie | partie.sav et partie.bak, 440 octets, modifiés à 12 h 27 |

Lecture : avec l'écriture dans un fil, le jeu reste à 60 images par seconde et aucune fenêtre
n'a de pic lié à une sauvegarde. À titre indicatif, la série du 23 décembre, où l'écriture se
faisait dans le fil du jeu, avait des pires cas allant jusqu'à 20 541 us ; les deux séries n'ont
pas le même scénario, donc on ne conclut pas à un gain, seulement à l'absence de pic.

Limites : mesure en Debug, sur un disque rapide, sans phases chronométrées. Le cas où une
écriture est encore en cours quand la suivante est demandée (la nouvelle est sautée) n'a pas
eu lieu pendant cet essai : il a été vérifié seulement par une simulation de disque lent, qui
n'est pas dans le dépôt.
## Fermeture brutale et reprise de la partie (semaine 4)

Machine : Intel Core i3-1115G4, 7,7 Go, Windows, DirectX 11. Configuration : Debug, lancé avec
jenga11 run Jeu. Date : 23 décembre 2026. Journaux : logs/app_*.log (lignes « [sauvegarde] »).

Méthode : la partie est jouée jusqu'à plusieurs fins de tour (une sauvegarde est écrite à
chaque fin de tour, quand tout est à l'arrêt), puis le jeu est arrêté de force avec
taskkill /F /IM Jeu.exe, puis relancé.

| Moment | Relevé |
|---|---|
| Avant l'arrêt, 11 h 37 min 33 s | sauvegarde de l'étape 259 |
| Avant l'arrêt, 11 h 37 min 36 s | sauvegarde de l'étape 283 (la dernière) |
| Dossier de données de l'utilisateur, FootMboa | partie.sav et partie.bak, 440 octets chacun, modifiés à 11 h 37 ; pas de partie.tmp |
| Après le relancement, 11 h 39 min 46 s | « partie reprise : étape 283, score 1 - 0 » |
| Ensuite, de 11 h 39 min 59 s à 11 h 41 min 48 s | 18 nouvelles sauvegardes sans erreur, de l'étape 566 à l'étape 4045 |

Lecture : la partie reprend à l'étape de la dernière sauvegarde avant l'arrêt. Le jeu a ensuite
continué normalement.

Limites : le moment exact de l'arrêt (en plein tir ou entre deux tirs) et ce qui était affiché
à l'écran avant l'arrêt n'ont pas été notés ; la reprise est donc prouvée par les journaux, pas
par un relevé de l'écran. Un arrêt de force du programme ne dit rien d'une coupure de courant :
Flush vide les tampons du programme, mais le système peut garder les données en mémoire. Un
arrêt en plein tir fait perdre ce tir. Essai à refaire sur la machine de livraison en semaine 6.

### Coût de la sauvegarde sur le temps d'image

Série du 23 décembre 2026, de 05 h 28 à 05 h 31 (Debug, même machine) : 13 fenêtres de 5 s,
pendant lesquelles 7 sauvegardes ont été écrites (étapes 3353 à 4987). Moyennes des fenêtres :
16 617 à 16 710 us (60 images par seconde). Pire cas : 17 870 à 20 541 us. Les fenêtres
n'ont pas été rattachées une à une aux sauvegardes ; aucun ralentissement durable n'est visible.

## Reprise après fermeture avec l'écriture dans un fil (29 décembre 2026)

Machine : Intel Core i3-1115G4, 7,7 Go, Windows, DirectX 11. Configuration : non notée.
Journaux : logs/app_2026-12-29_*.log. Les sessions 1 et 3 se terminent par les lignes d'arrêt
(« Shutdown ») ; la session 2 n'en a aucune, ce qui correspond à un arrêt brutal (commande non notée).

| Session | Début | Départ | Sauvegardes lancées (étapes) | Fenêtres de 5 s |
|---|---|---|---|---|
| 1 | 08 h 48 min 12 s | partie neuve | 262, 513, 779 | 9 |
| 2 | 08 h 50 min 16 s | reprise à l'étape 779, score 0 - 0 | 825 | 3 |
| 3 | 08 h 51 min 04 s | reprise à l'étape 825, score 0 - 1 | 1088 à 4539 (16 écritures) | 23 |

Lecture : à chaque relancement, la partie reprend à l'étape de la dernière écriture lancée, y compris
après la session 2 (étape 825) : les fichiers ont été relus sans erreur.

Pics de temps d'image, 3 fenêtres sur 35 : 46 848 us, 35 837 us et 26 099 us. Seule la première
contient le lancement d'une sauvegarde (étape 779). La cause des pics n'est pas établie.

Limites : la reprise est prouvée par les journaux, pas par un relevé de l'écran.

## Vérification des tests et nouvelles suites sur la machine de Yann (semaine 5)

Machine : hôte Windows 11 64 bits, Intel Core i7-1065G7 (4 coeurs, 8 threads), 15,8 Go,
WSL2 Ubuntu 22.04.5 LTS. Compilateurs : `g++ 11.4.0` et `clang++ 14.0.0`. En-têtes du kit
Canvas du `2026-10-13 07:59`. Date : 30 décembre 2026.

Méthode : compilation directe de `tests/*.cpp` avec `-std=c++17 -Wall -Wextra -Werror` en
Debug (`-g -O0`) et en Release (`-O2 -DNDEBUG`), chronométrée par `/usr/bin/time -f`.

| État mesuré | Suites | Compilateur et mode | Compilation | Exécution | Sortie |
|---|---|---|---|---|---|
| `main` (`944d065`) | 10 (`TestFixe` à `TestMiTemps`) | `g++ 11.4.0` Debug | 3,85 s | 2,06 s | 0 |
| `main` (`944d065`) | 10 (`TestFixe` à `TestMiTemps`) | `g++ 11.4.0` Release | 9,61 s | 0,77 s | 0 |
| `main` (`944d065`) | 10 (`TestFixe` à `TestMiTemps`) | `clang++ 14.0.0` Debug | 2,78 s | 2,44 s | 0 |
| `main` (`944d065`) | 10 (`TestFixe` à `TestMiTemps`) | `clang++ 14.0.0` Release | 6,67 s | 0,79 s | 0 |
| `yann/reglages` (`58a855a`) | 11 (+ `TestReglages`) | `g++ 11.4.0` Debug | 5,07 s | 2,17 s | 0 |
| `yann/reglages` (`58a855a`) | 11 (+ `TestReglages`) | `g++ 11.4.0` Release | 10,47 s | 0,95 s | 0 |
| `yann/reglages` (`58a855a`) | 11 (+ `TestReglages`) | `clang++ 14.0.0` Debug | 5,11 s | 2,46 s | 0 |
| `yann/reglages` (`58a855a`) | 11 (+ `TestReglages`) | `clang++ 14.0.0` Release | 6,16 s | 0,69 s | 0 |
| `yann/meilleurs-scores` (`91194a6`) | 11 (+ `TestMeilleursScores`) | `g++ 11.4.0` Debug | 5,16 s | 2,89 s | 0 |
| `yann/meilleurs-scores` (`91194a6`) | 11 (+ `TestMeilleursScores`) | `g++ 11.4.0` Release | 12,26 s | 0,82 s | 0 |
| `yann/meilleurs-scores` (`91194a6`) | 11 (+ `TestMeilleursScores`) | `clang++ 14.0.0` Debug | 3,73 s | 2,06 s | 0 |
| `yann/meilleurs-scores` (`91194a6`) | 11 (+ `TestMeilleursScores`) | `clang++ 14.0.0` Release | 5,49 s | 0,68 s | 0 |

Lecture : aucun avertissement ni échec dans les 12 exécutions. Les deux empreintes de
référence (`15425231169446512593` dans `tests/test_monde.cpp` et `5766137111498823020`
dans `tests/test_copies.cpp` et `tests/test_sauvegarde.cpp`) sont identiques sur le
processeur de Yann (`Core i7-1065G7` sous Ubuntu WSL2) et sur celui d'Albert (`Core i3-1115G4`
sous Windows). L'exécution dure ~2 à 3 s en Debug et ~0,7 à 0,95 s en Release, principalement
à cause du scénario de 2 894 pas de `TestCopies` et `TestSauvegarde`.

Limites : les deux machines sont x86-64 ; cette série porte uniquement sur les tests console
de `regles/` et `reseau/`, sans nouvelle mesure de temps d'image de la fenêtre `Jeu` sous
Windows.
