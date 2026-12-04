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
