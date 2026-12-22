# Format des fichiers de sauvegarde (version 1)

Tous les nombres sont écrits sur 4 octets entiers, en petit-boutiste (octet de poids faible
d'abord), avec les fonctions de reseau/Message.h. Un Fixe est enregistré par sa valeur
brute (le champ `raw`, qui vaut 65536 fois la valeur réelle).

## En-tête commun (4 octets)

| Décalage | Taille | Contenu |
|---|---|---|
| 0 | 2 | lettres `F` `S` (0x46, 0x53) |
| 2 | 1 | numéro de version du format (aujourd'hui 1) |
| 3 | 1 | type : 1 = partie, 2 = réglages, 3 = meilleurs scores |

Les réglages et les meilleurs scores (type 2 et 3) sont décrits par Yann dans la suite
de ce fichier. Un jeu qui rencontre une version ou un type qu'il ne connaît pas refuse
le fichier.

## Type 1 : partie (440 octets)

| Décalage | Taille | Contenu |
|---|---|---|
| 0 | 4 | en-tête (voir plus haut) |
| 4 | 4 | étape (nombre de pas déjà joués) |
| 8 | 4 | trait (0 ou 1) |
| 12 | 4 | tours joués par l'équipe 0 |
| 16 | 4 | tours joués par l'équipe 1 |
| 20 | 4 | tours par équipe (10 ou 20) |
| 24 | 4 | équipe qui vient d'encaisser (-1, 0 ou 1) |
| 28 | 4 | résultat (0 en cours, 1 victoire équipe 0, 2 victoire équipe 1, 3 nul) |
| 32 | 4 | score de l'équipe 0 |
| 36 | 4 | score de l'équipe 1 |
| 40 | 4 | nombre de capsules (0 à 10) |
| 44 | 4 | nombre de buts (0 à 2) |
| 48 | 28 | ballon : id, pos.x, pos.y, vit.x, vit.y, depart.x, depart.y |
| 76 | 320 | 10 capsules de 32 octets : id, equipe, pos.x, pos.y, vit.x, vit.y, depart.x, depart.y |
| 396 | 32 | 2 buts de 16 octets : id, equipe, pos.x, pos.y |
| 428 | 8 | empreinte de l'état au moment de la sauvegarde (64 bits) |
| 436 | 4 | somme de contrôle FNV-1a 32 bits des octets 0 à 435 |

Les emplacements de capsules ou de buts non utilisés sont remplis de zéros.

## Quand le fichier est refusé

Le jeu refuse le fichier (et reprend avec une partie neuve) si : la taille n'est pas 440,
les lettres ne sont pas FS, la version n'est pas 1, le type n'est pas 1, la somme de
contrôle ne correspond pas, une valeur est hors limites (trait, résultat, nombres de
capsules ou de buts), ou si l'empreinte recalculée après le chargement diffère de celle
enregistrée.

## Écriture sur le disque

Le jeu écrit les octets dans un fichier temporaire, puis le renomme pour remplacer
l'ancienne sauvegarde : une coupure en cours d'écriture n'abîme que le fichier temporaire.
L'emplacement et le nom du fichier seront fixés jeudi, en lisant NKFileSystem.
