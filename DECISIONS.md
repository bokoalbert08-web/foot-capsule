# Décisions

## Décision 1 (S1) : le mode à deux

**Problème.** Le sujet demande deux joueurs, chacun sur sa machine. Il faut
décider comment ils jouent ensemble.

**Option A.** Réseau local avec NKNetwork : une machine accueille la partie,
l'autre la rejoint par son adresse.

**Option B.** Deux joueurs sur la même machine, sans réseau.

**Choix.** Option A, le réseau local.

**Raison.** Le sujet repose sur la vérification entre deux machines : seule la
pichenette passe par le réseau, et une empreinte de l'état final prouve que les
deux calculent la même partie. Sans réseau, cette vérification n'a plus de
sens. Le kit Canvas contient NKNetwork (il figure dans la liste de KIT.txt), donc
le réseau est possible avec nos outils. La logique du jeu sera séparée de
l'écran et du réseau : si le réseau posait un problème, un mode sur une seule
machine resterait réalisable avec deux copies de la même logique.

## Décision 2 (S1) : les nombres de la physique

**Problème.** Deux machines différentes doivent calculer exactement la même
course des capsules. Les nombres décimaux (float, double) peuvent donner des
résultats légèrement différents d'un processeur à l'autre, et après quelques
chocs les deux parties ne seraient plus d'accord.

**Option A.** Nombres décimaux (float ou double).

**Option B.** Virgule fixe : des nombres entiers dont les derniers chiffres
représentent la partie décimale, par exemple au format 16.16.

**Choix.** Option B, la virgule fixe en entiers, avec des entiers 64 bits pour
les résultats intermédiaires des multiplications.

**Raison.** Les calculs sur les entiers donnent le même résultat sur tous les
processeurs, ce qui est la condition du jeu. Les décimaux n'offrent pas cette
garantie. La virgule fixe demande un peu plus d'écriture (multiplication et
division à écrire nous-mêmes), mais le jeu n'a besoin que d'additions,
de multiplications, de comparaisons et d'une racine carrée entière. Le dossier
regles/ n'utilisera donc aucun float ni double.

## Décision 3 (S1) : le pas de temps

**Problème.** La physique avance par petits pas de temps. Il faut décider
comment ils sont comptés.

**Option A.** Pas variable : on utilise le temps réel écoulé entre deux images
à l'écran.

**Option B.** Pas fixe : un nombre entier de pas (« ticks »), toujours de la même
durée, quelle que soit la machine.

**Choix.** Option B, le pas fixe, avec 60 pas de simulation par seconde.

**Raison.** Avec un pas variable, une machine lente et une machine rapide
n'avancent pas par les mêmes pas, et leurs courses divergent. Avec un pas fixe,
la course dépend seulement du nombre de pas et de la pichenette, donc la même
partie peut être rejouée à l'identique : c'est nécessaire pour le ralenti du
but et pour les tests. Le temps réel ne sert qu'à l'affichage. La logique
(regles/) ne lit jamais l'horloge.

## Décision 4 (S2) : de la visée à la pichenette

**Problème.** Le joueur vise avec la souris, donc avec des positions en pixels
et des nombres décimaux. Les deux machines doivent pourtant appliquer exactement
la même pichenette, et c'est elle qui passera par le réseau. Il faut décider où
se fait la conversion.

**Option A.** Envoyer au réseau le geste brut (la position du pointeur en
décimaux) et laisser chaque machine calculer la vitesse de son côté.

**Option B.** Calculer la vitesse sur la machine du joueur, la convertir en
entiers (vx, vy), et n'envoyer que (capsule, vx, vy).

**Choix.** Option B : la conversion se fait sur la machine du joueur qui tire, et
seul le triplet d'entiers (capsule, vx, vy) passe par le réseau.

**Raison.** Deux machines doivent appliquer exactement la même pichenette. Avec
l'option A, chacune referait le calcul en décimaux (racine carrée,
multiplication) : la décision 2 a déjà écarté ce risque, car deux processeurs
peuvent donner des résultats légèrement différents. De plus, la position du
pointeur est en pixels et dépend de la taille de la fenêtre de chaque joueur
(échelle et décalage du terrain) : deux machines ne liraient pas le même geste.
Avec l'option B, la seule conversion de décimal vers entier se fait dans
CalculerTir, sur une seule machine, et ce qui part est un triplet d'entiers sans
ambiguïté. C'est aussi ce qui permettra de rejouer le but au ralenti à partir de
la seule pichenette enregistrée (capsule, vx, vy), et de la comparer entre
machines dans un test. Conséquence : la machine qui reçoit ne recalcule pas le
tir, elle vérifie seulement que la capsule appartient à l'équipe qui a le trait
et que vx et vy ne dépassent pas le maximum possible (150 x 5 = 750), ce qui
sera écrit en S3. La limite de ce choix est que le joueur adverse doit faire
confiance à la vitesse reçue, ce qui est acceptable pour un jeu entre amis.

## Décision 5 (S3) : la distance entre deux objets

**Problème.** Pour les collisions, la logique doit connaître la distance entre
deux capsules, donc calculer une racine carrée. Il faut décider avec quels
nombres.

**Option A.** Racine carrée en décimaux (float).

**Option B.** Racine carrée entière, écrite à la main (méthode de Newton sur des
entiers de 64 bits), appliquée aux valeurs brutes de la virgule fixe.

**Choix.** Option B : RacineEntiere et DistanceFixe, dans regles/Maths.h.

**Raison.** La décision 2 pose une règle simple : aucun float dans regles/. Avec
l'option A, il aurait fallu convertir en décimaux puis revenir aux entiers, et nous
ne maîtrisons ni la façon dont le moteur écrit sa racine carrée, ni les options de
compilation de chaque machine. La racine entière ne dépend que d'additions, de
multiplications et de divisions entières : son résultat est le même partout, et elle
se vérifie entièrement par un test (pour tout n de 0 à 20000, r x r <= n <
(r+1) x (r+1)). Le coût est négligeable : au plus quelques dizaines d'itérations
pour chacune des 45 paires de capsules à chaque pas. Limite : les calculs passent par
des entiers de 64 bits ; le carré de la plus grande distance du terrain (environ
3,8 x 10^15) tient très largement dans cette taille (environ 9,2 x 10^18).

## Décision 6 (S3) : où vivent le trait, les tours et le résultat

**Problème.** Pour finir une partie, il faut savoir quelle équipe a le trait, combien
de tours chacune a joués, et qui a gagné. Jusqu'ici, le trait était dans la
classe de l'écran (Jeu). Il faut décider si ces informations restent dans l'écran
ou passent dans la logique (Monde).

**Option A.** Garder le trait et le compte des tours dans Jeu, et ne mettre dans
Monde que le score.

**Option B.** Mettre le trait, le compte des tours, l'équipe qui vient d'encaisser
et le résultat de la partie dans Monde, avec une fonction FinDuTour() que l'écran
appelle quand tout s'est arrêté.

**Choix.** Option B.

**Raison.** Le sujet impose que deux machines s'arrêtent exactement au même moment :
c'est pour cela que la durée se compte en tours et non en minutes. Si le compte des
tours vivait dans l'écran, chaque machine le tiendrait séparément et l'empreinte de
l'état ne pourrait pas détecter un désaccord. Avec l'option B, le trait, les tours
et le résultat font partie de l'empreinte, donc deux machines qui divergent sur
« à qui le tour » sont repérées comme elles le seraient pour une position. De plus,
la décision 4 demande de vérifier à la réception qu'une pichenette vient de
l'équipe qui a le trait : cette vérification a besoin du trait dans la logique,
que le réseau peut lire sans toucher à l'écran. Enfin, tout ce qui est dans Monde
se teste sans fenêtre : les tests de victoire, d'égalité et de rengagement tournent
en console. Après un but, c'est l'équipe qui a encaissé qui rengage : la fonction
retient l'équipe qui a encaissé pendant le tour, et passe le trait à cette équipe
à la fin du tour au lieu de le donner à l'adversaire. Le but est contrôlé une seule
fois par pas, après tous les chocs, pour qu'il ne soit jamais compté deux fois.
**Limite.** C'est l'écran (et plus tard la partie en réseau) qui doit penser à
appeler FinDuTour() quand tout s'est arrêté : si on l'oublie, le tour ne passe
pas. Le test de FinDuTour() protège la règle, mais pas l'appel lui-même ; il faudra
le vérifier aussi dans la partie en réseau.

## Décision 7 (S4) : que contient une sauvegarde et comment l'écrire

**Problème.** Une partie doit pouvoir reprendre après une fermeture brutale du jeu, en ne
perdant que les dernières secondes. Il faut décider : (1) ce qu'on enregistre, (2) avec
quel codage des octets, (3) comment on écrit le fichier sur le disque.

**Options pour ce qu'on enregistre.**
A. L'état complet : positions et vitesses des capsules et du ballon, scores, trait, tours,
résultat, étape.
B. Seulement les tirs joués depuis le début, qu'on rejoue au chargement.

**Options pour le codage.**
C. Réutiliser les fonctions de reseau/Message.h écrites par Yann (octets en petit-boutiste,
somme de contrôle FNV-1a 32 bits).
D. Écrire un codage à part pour la sauvegarde.

**Options pour l'écriture.**
E. Écrire les octets dans un fichier temporaire, puis le renommer pour remplacer l'ancien.
F. Écrire directement dans le fichier de sauvegarde.

**Choix.** A, C et E.

**Raison.** (A) L'état complet se relit sans dépendre de la physique : si on la modifie plus
tard, une ancienne sauvegarde se recharge quand même telle qu'elle était. Les tirs joués
donneraient une autre partie. Pour ne rien oublier dans l'état, on enregistre aussi
l'empreinte du moment, et au chargement on la recalcule : si elle diffère, le fichier est
refusé. On enregistre aussi les positions de départ et les buts, car l'empreinte ne les
couvre pas et la partie en a besoin pour rengager après un but ; un test reprend une
partie chargée et vérifie qu'elle reste identique à l'originale. (C) Un seul codage à
défendre dans le projet, déjà testé par les tests réseau, et il est indépendant de
l'ordre des octets du processeur. Le fichier a le même en-tête que les messages réseau,
avec un type (partie, réglages, meilleurs scores), donc les réglages et les meilleurs
scores utiliseront la même enveloppe. (E) Si le jeu est arrêté au milieu de l'écriture,
seul le fichier temporaire est abîmé : l'ancienne sauvegarde reste intacte, et on ne
perd que ce qui s'est passé depuis. En écrivant directement, une coupure au mauvais
moment laisserait un fichier à moitié écrit, donc inutilisable.

**Limite.** La sauvegarde se fait à la fin de chaque tour, quand tout est à l'arrêt : une
fermeture brutale en plein tir fait perdre ce tir. Le fichier fait 440 octets, de
taille fixe, pour 10 capsules et 2 buts : changer ces nombres demanderait une nouvelle
version du format. Le fichier utilise les fonctions de reseau/Message.h depuis regles/ :
si on veut séparer les dossiers plus nettement, on déplacera ces fonctions d'octets dans
un fichier commun. Enfin, le renommage remplace l'ancien fichier en une seule opération
sur la plupart des systèmes ; c'est à vérifier dans NKFileSystem avant de s'y fier.

**Précision de la décision 7, après lecture de NKFileSystem.** La documentation de
NkFile::Move ne garantit pas qu'un renommage remplace un fichier existant. Le fichier
temporaire est donc suivi d'un échange en deux déplacements (partie.sav devient
partie.bak, puis partie.tmp devient partie.sav), et la lecture essaie les trois fichiers
dans l'ordre. Un arrêt à n'importe quelle étape laisse toujours au moins une partie
complète : c'est vérifié par une simulation d'arrêt à chaque étape. Flush vide les tampons
du programme, ce qui protège d'un arrêt du jeu, mais pas forcément d'une coupure de courant.

**Précision de la décision 7 : l'écriture dans un fil de travail.** L'écriture sur le disque se
fait dans un fil de NKThreading, pour qu'un disque lent ne bloque jamais l'image. Le fil du jeu
code la partie en octets (instantané) et ne confie au fil de travail qu'une copie de ces octets :
le fil de travail n'a donc jamais accès à la partie en cours. Il n'y a qu'une écriture à la
fois : si la précédente n'est pas finie, la nouvelle est sautée et la prochaine fin de tour
réessaiera, plutôt que de faire attendre le jeu. Le résultat de l'écriture (réussi ou échoué)
est lu au tour suivant par le fil du jeu, qui est le seul à écrire dans le journal. À la
fermeture du jeu, on attend la fin de l'écriture en cours. Le chargement au démarrage reste
dans le fil du jeu : il lit 440 octets avant le premier affichage.
