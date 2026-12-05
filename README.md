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
