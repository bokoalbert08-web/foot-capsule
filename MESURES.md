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
