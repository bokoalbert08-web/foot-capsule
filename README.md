# Foot Mboa

Foot Mboa est un jeu de foot à capsules pour deux joueurs, chacun sur son
ordinateur, au tour par tour : on pousse une capsule d'une pichenette pour
envoyer le ballon dans le but adverse. Les deux machines calculent exactement
la même partie grâce à une physique déterministe en virgule fixe. Projet
AN2-J06 (ANI-2053), moteur Nkentseu.

## Construire

Prérequis : Windows 64 bits, Jenga, et le kit Canvas placé à côté du dépôt :

    C:\projets\Kits\Canvas
    C:\projets\foot-capsule

Dans le dépôt :

    jenga build --config Debug --target TestRegles

## Lancer les tests

    ./tests/lancer_tests.sh

Le code de sortie est 0 si tous les tests passent, en Debug et en Release.

## Jouer à deux

Pas encore disponible : le réseau est prévu pour la semaine S3.

## Version du kit

Kit Canvas construit le 2026-10-13 07:59, avec Jenga 2.8.18. Les essais ont
été faits avec Jenga 2.8.1.

## Vidéo

Lien à ajouter en S6.

## Construire et lancer la fenêtre

Le kit Canvas a été construit avec la bibliothèque C++ libc++ (clang) : il ne se
lie qu'avec le Jenga de NKCode (version 2.11.0 ou plus récente), qui choisit la
chaîne clang-mingw. Le Jenga 2.8.1 de ~/Jenga choisit un autre compilateur
(MSYS2, libstdc++) et la liaison échoue.

    C:\Users\O\AppData\Local\Programs\NKCode\tools\jenga.cmd build --config Debug --target Jeu
    C:\Users\O\AppData\Local\Programs\NKCode\tools\jenga.cmd run Jeu

Le chemin de NKCode peut changer d'une machine à l'autre. Les tests de regles/
(./tests/lancer_tests.sh) passent avec le Jenga de NKCode 2.11.0 et, sur la machine
d'Albert, avec le Jenga 2.8.1. Sur la machine de Yann, Jenga 2.9.0 avec MSYS2 refuse
la construction, car le kit Canvas exige libc++ : il a donc vérifié les tests sous
WSL2 Ubuntu (voir MESURES.md).
