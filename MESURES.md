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

À remplir par Yann : son processeur, sa mémoire, le résultat de
./tests/lancer_tests.sh, et si l'empreinte de référence est identique.

## Temps d'image (semaine 2)

À mesurer quand la fenêtre affichera le jeu : temps d'image moyen et pire cas,
sur la machine de chaque membre.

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
| Debug n°1 | <ce que j'ai fait> | 10 | 16 696 à 16 954 us (16 877 us en moyenne) | 18 259 us |
| Debug n°2 | <ce que j'ai fait> | 7 | 18 238 à 30 596 us (27 538 us en moyenne) | 45 285 us |
| Release n°1 | <ce que j'ai fait> | 10 | 16 607 à 16 796 us (16 735 us en moyenne) | 35 926 us (une image), sinon 20 717 us |
| Release n°2 | <ce que j'ai fait> | 11 | 16 672 à 16 881 us (16 782 us en moyenne) | 29 629 us (une image), sinon 18 191 us |

Lecture : en Release, le jeu reste à environ 60 images par seconde (16,7 ms).
En Debug, la série n°2 tombe à environ 36 images par seconde (27,5 ms en
moyenne, 30 ms dans les dernières fenêtres). Cause non établie : à étudier en
semaine 3.

Limites : cette mesure donne l'intervalle entre deux images, pas le temps de
calcul et de dessin. La synchronisation verticale ramène la moyenne vers 16,7 ms
tant que le jeu tient la cadence.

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
