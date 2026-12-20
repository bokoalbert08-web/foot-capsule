# Explications de Monde.h (Albert Boko, semaine 3)

## 1. Les types : une famille d'objets

**Objet** contient ce qui est commun à tout ce qui est dans le monde : `id` (numéro
d'identification, mélangé dans l'empreinte), `pos` (position), `vit` (vitesse, en unités
par seconde) et `depart` (la position de départ de cet objet, retrouvée après un but).
Le champ `genre` a été retiré le 20 décembre : il n'était lu nulle part, car Monde distingue déjà les objets par leur tableau (capsules, ballon, buts).

**Capsule, Ballon, But** héritent d'Objet : ils forment une famille, donc les mêmes
fonctions marchent pour tous sans être réécrites (`AvancerObjet`, `ResoudreChoc`,
`MixerObjet` prennent n'importe quel Objet). Le sujet exige d'ailleurs « au moins 3
sortes d'objets d'une même famille ». Chacun ajoute son champ : la capsule a une
`equipe` (0 ou 1), le but a l'équipe qui le défend, le ballon n'ajoute rien. Les buts ne
bougent jamais : ce n'est donc pas « parce qu'ils bougent » qu'ils héritent d'Objet.

**Vec2** est un couple (x, y) de Fixe. **Resultat** dit si la partie est en cours, gagnée
par l'équipe 0 ou 1, ou nulle. **Evenement** note ce qui s'est passé (un choc, un but) et
sa force, pour que l'écran puisse jouer un son (voir la partie 9).

## 2. La virgule fixe (Fixe.h)

**Pourquoi pas de float ?** Un float peut donner un résultat différent d'un processeur ou
d'un compilateur à l'autre (arrondis, instructions combinées, précision intermédiaire).
Deux machines qui calculent la même partie doivent trouver exactement le même résultat :
on utilise donc des entiers, dont le calcul est le même partout.

**Comment ça marche.** Un `Fixe` est un entier de 32 bits `raw` dont les 16 derniers bits
sont la partie décimale : 1,0 est stocké 65536, 0,5 est stocké 32768.
- `DepuisEntier(n)` multiplie n par 65536 ; `VersEntier()` divise par 65536 (la partie entière).
- `DepuisBrut(b)` fabrique un Fixe directement à partir de la valeur stockée.
- `+` et `-` s'appliquent directement sur `raw`.
- `*` : on calcule le produit sur 64 bits (pour ne pas dépasser) puis on divise par 65536.
- `/` : on multiplie d'abord par 65536 sur 64 bits puis on divise ; la division par zéro
  renvoie 0 au lieu de planter.

## 3. Les constantes de Monde

- `largeur` = 800 et `hauteur` = 500 : la taille du terrain.
- `Dt()` = 1092 : un pas dure 1/60 s ; 65536 / 60 = 1092,27, arrondi vers zéro. Le pas
  de temps est fixe, indépendant de la vitesse de l'écran.
- `Frottement()` = 64225 : 64225 / 65536 = 0,98. À chaque pas, la vitesse est multipliée
  par 0,98, donc les objets ralentissent.
- `RayonCapsule()` = 22 et `RayonBallon()` = 12 : les rayons, en unités du terrain.
- `InvMasseCapsule()` = 16384 (0,25) et `InvMasseBallon()` = 1 : on stocke l'inverse de la
  masse (la capsule est quatre fois plus lourde que le ballon). Plus l'inverse est
  petit, moins l'objet est poussé.
- `Restitution()` = 58982 (0,9) : un choc garde 90 % de la vitesse relative.
- `SeuilArret()` = 2 : sous 2 unités par seconde, un objet est considéré à l'arrêt.
- `DemiOuvertureBut()` = 80 : l'ouverture d'un but fait 160 de haut, centrée sur son y.
- `ButsPourGagner()` = 5 ; `toursParEquipe` = 10 (match court).

## 4. Préparer le monde

- `AjouterCapsule(id, equipe, x, y)`, `PlacerBallon(id, x, y)` et `AjouterBut(...)`
  placent les objets. Pour les capsules et le ballon, la position de départ est copiée
  dans `depart` : c'est ce qui permet de tout remettre en place après un but. Les tableaux
  sont de taille fixe (10 capsules, 2 buts) : si c'est plein, on ne fait rien.
- `Pichenette(indice, vx, vy)` donne une vitesse entière à une capsule. C'est la seule
  entrée du joueur (et la seule chose qui passera par le réseau). Elle ne fait rien si la
  partie est finie ou si l'indice est invalide.
- `TousArretes()` est vrai quand toutes les vitesses sont exactement nulles : c'est le
  moment où le tour peut passer à l'autre joueur.

## 5. Faire avancer un objet

**AvancerObjet(o)** fait quatre choses, dans cet ordre :
1. il déplace l'objet : `pos = pos + vit × Dt` ;
2. il fait rebondir l'objet sur les bords (position ramenée au bord, vitesse inversée) et
   signale un `ChocBord` avec la vitesse de l'impact ;
3. il applique le frottement (vitesse × 0,98) ;
4. si une vitesse tombe sous 2 unités par seconde, il la met à 0 (sans cela, la vitesse
   mettrait plus de dix secondes à devenir nulle et `TousArretes` ne serait jamais vrai).

**Le ballon ne rebondit pas dans l'ouverture d'un but** (`peutMarquer = true`) : sinon le
rebond sur le bord le renverrait avant que le but soit vu.

**ButTraverse(p)** renvoie le numéro du but dont la ligne est franchie au point p, ou -1.
La ligne est franchie quand p dépasse le bord (x < 0 pour le but de gauche, x > largeur
pour celui de droite) ET que la distance verticale à l'axe du but est d'au plus 80.
Hors de l'ouverture, c'est un mur.

## 6. Les chocs

**Maths.h.** `RacineEntiere(n)` calcule le plus grand r tel que r × r ≤ n, par la méthode
de Newton sur des entiers 64 bits (sans float). `DistanceFixe(dx, dy)` calcule la longueur
d'un vecteur : comme `raw` vaut 65536 fois la valeur réelle, (dx.raw)² + (dy.raw)² vaut
65536² fois le carré de la longueur, donc sa racine entière est directement la longueur
en virgule fixe.

**ResoudreChoc(a, b)** ne fait rien si les deux objets ronds ne se touchent pas (distance
entre centres ≥ somme des rayons) ou s'ils ont le même centre. Sinon :
1. **La normale** n = (b − a) / distance : un vecteur de longueur 1 qui va de a vers b.
2. **La séparation** : le recouvrement (somme des rayons − distance) est réparti selon les
   inverses des masses, donc le plus léger recule le plus. On écarte a et b le long de n.
3. **La vitesse** : `vrel` = (vitesse de a − vitesse de b) · n. Si `vrel` ≤ 0, ils
   s'éloignent déjà : on ne change rien. Sinon c'est un vrai impact : on le signale à
   l'écran, puis on calcule l'impulsion `vrel × (1 + restitution) / (somme des inverses
   des masses)` et on la répartit : a perd `impulsion × invMasseA` le long de n, b gagne
   `impulsion × invMasseB`. La quantité de mouvement est conservée, et le choc perd un
   peu d'énergie (restitution 0,9).

## 7. Un pas de simulation (Pas)

L'ordre est toujours le même, pour que deux machines calculent la même chose :
1. si la partie est finie, on ne fait rien (le monde est figé) ;
2. on avance les capsules, puis le ballon ;
3. on résout les chocs capsule/capsule (deux à deux, par indice), puis chaque capsule
   contre le ballon ;
4. **un seul contrôle de but, après tous les chocs** : un but ne peut pas être compté
   deux fois ; si le ballon a franchi une ligne, on appelle `MarquerBut` ;
5. on augmente `etape`.

## 8. Le but, les tours et la fin de partie

- **RemettreEnPlace()** : chaque capsule et le ballon retrouvent leur `depart`, à l'arrêt.
- **MarquerBut(i)** : le but i est défendu par l'équipe `perdant` ; l'autre équipe marque.
  On augmente son score, on signale l'événement But, on remet tout en place, on retient
  `encaisseur = perdant`, et si le score atteint 5 la partie est gagnée.
- **FinDuTour()** : appelée par l'écran quand tout s'est arrêté après une pichenette. Elle
  compte le tour de l'équipe qui avait le trait, puis passe le trait : à l'adversaire
  normalement, mais à l'équipe qui a encaissé après un but (c'est elle qui rengage).
  Quand les deux équipes ont joué leurs tours, elle appelle `Conclure`.
- **Conclure()** : meilleur score gagne ; score égal, match nul.
- **Pourquoi le trait et les tours sont dans Monde** (décision 6) : la durée se compte en
  tours pour que deux machines s'arrêtent au même moment ; le trait, les tours et le
  résultat sont dans l'empreinte, donc un désaccord sur « à qui le tour » se voit ; la
  vérification d'une pichenette reçue a besoin du trait ; et tout se teste sans fenêtre.

## 9. Les événements (pour le son)

La logique ne joue jamais de son (elle ne connaît pas NKAudio). `Signaler(type, intensite)`
ajoute un événement dans un tableau de 32 cases (chocs capsule/capsule, capsule/ballon,
bord, but), et si le tableau est plein on perd les plus récents. L'écran lit la liste après
chaque pas, joue le son (plus fort si l'impact est fort, rien si l'impact est très faible),
puis appelle `ViderEvenements()`. Les événements ne sont pas dans l'empreinte : ils se
déduisent de l'état, ils ne le décident pas.

## 10. L'empreinte

L'empreinte est un nombre de 64 bits (méthode FNV-1a) qui résume tout l'état. `Mixer`
prend un entier de 32 bits et le mélange **octet par octet**, du plus petit au plu grand,
donc le résultat ne dépend pas de l'ordre des octets du processeur : pour chaque octet, on
fait un « ou exclusif » avec l'empreinte, puis on la multiplie par le grand nombre premier
1099511628211. `MixerObjet` mélange `id`, `pos` et `vit`. `Empreinte` part de la valeur
de départ 14695981039346656037 et mélange l'étape, le nombre de capsules, les deux scores,
le trait, les tours joués, l'équipe qui a encaissé, le résultat, puis chaque capsule (avec
son équipe) et le ballon. Elle sert à vérifier que deux machines sont d'accord : si elles
partent du même état et reçoivent les mêmes pichenettes, leurs empreintes sont identiques
à chaque pas. Le test de 10 pas compare à la valeur de référence 15425231169446512593.

## 11. Les questions du dossier de suivi

- **Pourquoi un float peut-il donner un résultat différent sur deux processeurs ?** Voir la
  partie 2 : arrondis et précision intermédiaire peuvent différer ; les entiers non.
- **Si une machine tourne à 30 images par seconde au lieu de 60 ?** La logique avance
  d'un pas fixe de 1/60 s : l'écran en fait deux par image au lieu d'un. Le résultat de la
  partie est le même ; seul l'affichage est moins fluide.
- **Que perd-on si le réseau ne marche pas le jour de la livraison ?** Le jeu à deux
  machines. Il reste le jeu à deux joueurs sur une seule machine, au tour par tour.
- **Pourquoi regles/ n'inclut-il rien de NKWindow, NKCanvas, NKAudio ni NKNetwork ?** Pour
  que la logique se teste en console, sans fenêtre, sans son et sans réseau, et qu'elle
  donne le même résultat partout.
- **À quoi sert l'empreinte ?** Voir la partie 10.
- **Pourquoi le dépôt contient-il .gitignore et pas le dossier Build/ ?** Build/ contient
  les fichiers produits par la compilation : lourds, propres à chaque machine, et
  régénérables. Le fichier .gitignore dit à Git de les ignorer.
