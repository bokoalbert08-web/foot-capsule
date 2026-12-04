# Foot Mboa

## But

Foot Mboa est un jeu de foot à capsules pour deux joueurs, chacun sur son
ordinateur. Le terrain est vu de dessus. À tour de rôle, chacun pousse une de
ses capsules d'une pichenette pour envoyer le ballon dans le but adverse.

## Règles

Chaque équipe a 5 capsules sur le terrain, et il y a un seul ballon. À son
tour, un joueur choisit une de ses capsules, une direction et une force, puis
lance la pichenette. Les capsules et le ballon roulent, se heurtent et
rebondissent contre les bords du terrain. Quand tout s'est arrêté de bouger,
le tour passe à l'adversaire. Un seul joueur agit à la fois.

## Victoire

La première équipe qui marque 5 buts gagne la partie. Si le nombre de tours
prévu est écoulé avant, l'équipe qui a le meilleur score gagne.

## Défaite et égalité

L'équipe qui a le moins de buts à la fin de la partie perd. Si les deux
équipes ont le même nombre de buts à la fin des tours, le match est nul.

## Durée d'un match

Un match court dure 10 tours par équipe, soit environ 5 minutes. Un match long
dure 20 tours par équipe, soit environ 10 minutes. La durée se compte en
tours et non en minutes, pour que les deux machines s'arrêtent exactement au
même moment.

## Après un but

L'équipe qui a encaissé le but rengage. Toutes les capsules et le ballon
reviennent à leurs positions de départ, ce qui permet de rejouer la partie à
l'identique.

## Mode à deux

Deux joueurs jouent en réseau local, chacun sur sa machine : l'une accueille la
partie, l'autre la rejoint grâce à son adresse. Seule la pichenette (capsule,
direction, force) passe par le réseau. Chaque machine calcule ensuite elle-même
la course des capsules, et les deux vérifient à la fin du tour que leur état
est le même.

## Ce que ce sujet ajoute

- Une physique déterministe, en nombres entiers ou en virgule fixe, pour que
  deux machines calculent la même course au pixel près.
- Une empreinte de l'état final, échangée entre les deux machines pour vérifier
  qu'elles sont d'accord.
- Le son des chocs selon la vitesse : capsule contre capsule, contre le ballon,
  contre le bord.
- Le ralenti du but, rejoué à partir de la seule pichenette enregistrée.

## Extensions prévues

- Cinq remplaçants par équipe, avec des règles de remplacement.
- Une mort subite en cas d'égalité à la fin du match.
- Un tournoi de quartier, avec l'équipe de capsules de chaque joueur
  enregistrée.
