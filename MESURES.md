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
| Yann : Intel Core i7-1065G7, Ubuntu (WSL2) | g++ 11.4.0 et clang++ 14.0.0, Debug puis Release | OK (code de sortie 0) dans les quatre configurations sur main (6ed007c) | 20 décembre 2026 |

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


## Mesures de Yann (semaine 3, 20 décembre 2026)

État du dépôt mesuré : `main` au commit `6ed007c` (20 décembre 2026), qui inclut les
7 suites de tests (`TestFixe`, `TestMonde`, `TestMaths`, `TestCollisions`, `TestButs`,
`TestEvenements` et `TestReseau`) ainsi que les 6 sons de `ressources/`.
Machine : Intel Core i7-1065G7 (4 cœurs, 8 threads), 15,8 Go hôte Windows 11, WSL2
Ubuntu 22.04.5 LTS (7,6 Go alloués, WSLg actif), `g++ 11.4.0`, `clang++ 14.0.0`,
kit Canvas du 2026-10-13 07:59 et bibliothèques Debug-Linux de Nkentseu (`039421b1`).

### Tests de `regles/` et `reseau/` (7 suites, semaine 3)

| Mesure | Valeur | Méthode | Date |
|---|---|---|---|
| Construction de TestRegles (g++ 11.4.0, `-std=c++17 -g -O0 -Wall`) | 2,18 s | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Exécution de TestRegles (Debug g++) | 0,02 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Construction de TestRegles (g++ 11.4.0, `-std=c++17 -O2 -DNDEBUG -Wall`) | 3,88 s | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Exécution de TestRegles (Release g++) | 0,00 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Construction de TestRegles (clang++ 14.0.0, `-std=c++17 -g -O0 -Wall`) | 1,75 s | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Exécution de TestRegles (Debug clang++) | 0,01 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Construction de TestRegles (clang++ 14.0.0, `-std=c++17 -O2 -DNDEBUG -Wall`) | 3,31 s | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Exécution de TestRegles (Release clang++) | 0,00 s (code de sortie 0) | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |
| Construction de Jeu S3 (clang++ 14.0.0, Debug-Linux Nkentseu `039421b1`) | 5,85 s | `/usr/bin/time` sous Ubuntu WSL2 | 20 décembre 2026 |

Déterminisme : les 4 exécutions (Debug et Release, `g++` et `clang++`) sortent toutes
avec le code `0` sans avertissement et confirment l'empreinte de référence de la
semaine 3 (`15425231169446512593` dans `tests/test_monde.cpp:85`) sur le processeur
Intel Core i7-1065G7.

### Temps d'image sur la machine de Yann (semaine 3)

Méthode : même instrumentation dans `ecran/Jeu.cpp` (fenêtres de 5 s après 60 images
ignorées, relevées dans `logs/app.log` le 20 décembre 2026 entre 23 h 48 min 26 s et
23 h 48 min 51 s). Fenêtre `960 x 640` sous WSLg, OpenGL 4.5 logiciel Mesa `llvmpipe`
(LLVM 15.0.7), planche `ressources/halo.png` chargée (`768 x 96`), police `DroidSans`
chargée. Note audio : sous WSL2, la ligne `[son] le moteur audio n'a pas pu demarrer :
jeu sans son` apparaît au lancement ; le jeu tourne proprement sans planter mais sans
sortie audio active.

| Série | Situation | Fenêtres de 5 s | Moyenne (des 5 s) | Pire cas |
|---|---|---|---|---|
| Debug Linux WSLg S3 | fenêtre ouverte, sans interaction, sans son (1 604 images en 30 s) | 6 | 16 917 à 22 471 us (19 018 us en moyenne) | 45 651 us |

Détail des 6 fenêtres mesurées dans `logs/app.log` :
- 296 images : moyenne 16 922 us, pire 23 819 us
- 279 images : moyenne 17 957 us, pire 36 964 us
- 296 images : moyenne 16 917 us, pire 26 144 us
- 285 images : moyenne 17 611 us, pire 43 261 us
- 223 images : moyenne 22 471 us, pire 37 563 us
- 225 images : moyenne 22 232 us, pire 45 651 us

Lecture : sur les 4 premières fenêtres, le jeu tient entre 55,8 et 59,2 images par
seconde (16,9 à 18,0 ms en moyenne), puis descend à environ 44,8 images par seconde
(22,3 ms) sur les 2 dernières fenêtres, avec un pire cas de 45,7 ms. Par rapport à la
semaine 2 sur la même machine (`20 814 us` de moyenne, pire cas `66 186 us`), la
cadence reste du même ordre sous rendu logiciel Debug.

Limites : cette mesure donne l'intervalle entre deux images (et non le temps pur de
calcul et de dessin), en Debug logiciel (`llvmpipe`), fenêtre immobile et sans moteur
audio démarré sous WSL2 ; elle ne mesure donc ni le coût du son actif ni celui des
pichenettes en cours de partie.
