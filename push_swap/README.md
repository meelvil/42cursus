*This project has been created as part of the 42 curriculum by mbou-ani, edolemai.*

# 🔄 push_swap

> Trier une pile avec le moins de coups possible.

```
  ┌───┐   ┌───┐
  │ 3 │   │   │
  │ 1 │ → │   │   sa · pb · ra · rra ...
  │ 2 │   │   │
  └───┘   └───┘
    a       b
```

🚧 Projet en cours.

## Description

`push_swap` reçoit une liste d'entiers dans la pile `a` (le premier argument est au sommet), avec une pile `b` vide. Le programme doit afficher la suite d'opérations la plus courte possible pour trier `a` en ordre croissant.

| Opérations | Effet |
|------------|-------|
| `sa` `sb` `ss` | échange les deux éléments du sommet |
| `pa` `pb` | déplace le sommet d'une pile vers l'autre |
| `ra` `rb` `rr` | rotation : le premier devient le dernier |
| `rra` `rrb` `rrr` | rotation inverse : le dernier devient le premier |

## Instructions

```sh
make
./push_swap [--simple | --medium | --complex | --adaptive] 3 1 2
```

`--adaptive` est la stratégie par défaut. Une entrée invalide (non entier, hors des bornes d'un `int`, doublon, flag inconnu) affiche `Error` sur la sortie d'erreur. La limite est de 4096 nombres.

> ⚠️ `make` échoue pour l'instant : le Makefile cherche `algos/chunk.c` et `algos/radix.c`, les fichiers s'appellent `chunk_sort.c` et `radix_sort.c`.

## Avancement

- [x] Les 11 opérations, avec un compteur par opération
- [x] Parsing et gestion des erreurs
- [x] Calcul du désordre
- [x] Choix de la stratégie par flag ou selon le désordre
- [x] Algorithme simple O(n²)
- [ ] Algorithme medium O(n√n) (`chunk_sort` est vide)
- [ ] Algorithme complex O(n log n) (`radix_sort` est vide)
- [ ] Appel de l'algorithme choisi (le tri simple est toujours utilisé)
- [ ] Mode `--bench` (le flag renvoie `Error` actuellement)
- [ ] Sortie conforme : retirer les affichages de debug (désordre, stratégie, total, pile finale)
- [ ] Makefile : corriger les noms de fichiers et compiler `ft_printf` depuis ses sources
- [ ] Norme et benchmarks

## Algorithmes

### Désordre

Avant tout mouvement, on compte la proportion de paires mal ordonnées : 0 pour une pile triée, 1 pour une pile inversée.

| Désordre | Stratégie | Complexité visée | État |
|----------|-----------|------------------|------|
| < 0.2 | simple | O(n²) | fait |
| 0.2 à < 0.5 | medium (chunks) | O(n√n) | à faire |
| ≥ 0.5 | complex (radix) | O(n log n) | à faire |

Les seuils 0.2 et 0.5 sont ceux imposés par le sujet.

### Simple : extraction du minimum

Le fichier s'appelle `bubble_sort.c`, mais la méthode est un tri par sélection :

1. trouver le minimum de `a` ;
2. l'amener au sommet par le chemin le plus court (`ra` ou `rra`) ;
3. le pousser dans `b` (`pb`) ;
4. recommencer jusqu'à ce que `a` soit triée, puis tout ramener (`pa`).

Chaque extraction coûte au plus n/2 rotations et il y en a au plus n : O(n²) opérations. L'espace est O(n), les deux piles se partageant les n éléments.

## Contributions

- **mbou-ani** : _à compléter_
- **edolemai** : _à compléter_

## Resources

- Sujet `push_swap` (version 1.2)
- [Sorting algorithm](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)

### Usage de l'IA

- Claude : rédaction de l'état d'avancement dans ce README.
- _À compléter : autres usages (cours, code, debug)._
