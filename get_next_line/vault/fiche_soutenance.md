---
tags: [get_next_line, soutenance, revision]
---

# Fiche de révision : soutenance get_next_line

Voir aussi : [[static_variables]] · [[guide_projet_gnl]]

> [!tip] Comment réviser
> Les réponses sont repliées. Lis la question, réponds **à voix haute**, puis déplie. N'apprends pas les phrases par cœur : retiens le **pourquoi**.

---

## 1. Le pitch (à savoir sans hésiter)

> `get_next_line` renvoie, à chaque appel, la ligne suivante lue sur un file descriptor. La ligne contient son `\n`, sauf si le fichier se termine sans. Elle renvoie `NULL` quand il n'y a plus rien à lire ou en cas d'erreur. Comme `read` peut lire au-delà de la ligne, je garde le surplus dans une variable `static` pour l'appel suivant. La taille de lecture est fixée à la compilation par `BUFFER_SIZE`.

## 2. La carte du projet

| Fichier | Fonctions | Rôle |
|---|---|---|
| `get_next_line.c` | `get_next_line` | Vérifie les entrées et enchaîne les étapes |
| | `fill_read` (static) | Lit jusqu'à avoir un `\n` ou ne plus rien lire |
| | `extract_lines` (static) | Copie la ligne à renvoyer |
| | `keep_rest` (static) | Garde ce qui suit la ligne |
| | `free_all` (static) | Libère deux pointeurs et renvoie `NULL` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_substr`, `ft_strjoin` | Outils sur les chaînes |
| `get_next_line.h` | prototypes | `<stdlib.h>`, `<unistd.h>`, `BUFFER_SIZE` par défaut (14) |

```
get_next_line ─┬─ fill_read ──────┬─ read
               │                  ├─ ft_strchr
               │                  └─ ft_strjoin ─> ft_strlen
               ├─ extract_lines ───> ft_substr ──> ft_strlen
               └─ keep_rest ───────> ft_substr, ft_strlen
```

---

## 3. La variable `static`

> [!question]- C'est quoi une variable locale `static` ?
> Elle n'est visible que dans sa fonction, mais elle vit jusqu'à la fin du programme. Elle garde donc sa valeur d'un appel à l'autre. Elle n'est pas sur la stack, et elle n'est initialisée qu'une fois.

> [!question]- Pourquoi en as-tu besoin ici ?
> `read` lit par blocs de `BUFFER_SIZE`, sans tenir compte des lignes. Un bloc peut contenir la fin d'une ligne et le début de la suivante. Le fd a déjà avancé et je n'ai pas le droit d'utiliser `lseek` : je dois conserver ce surplus.

> [!question]- Que contient `static_str` ?
> Les caractères déjà lus mais pas encore renvoyés. C'est un pointeur vers un bloc alloué sur le heap, ou `NULL`.

> [!question]- Quelle est sa valeur au premier appel, sans initialisation écrite ?
> `NULL`. Une variable `static` non initialisée est mise à zéro.

> [!question]- Le texte est-il lui aussi « static » ?
> Non. Seul le **pointeur** est static. Le texte est sur le heap, alloué avec `malloc`, et reste là tant que je ne le libère pas.

> [!question]- Pourquoi pas une variable globale ?
> Le sujet les interdit. Et la `static` locale n'est accessible que depuis `get_next_line`.

> [!question]- `static` devant `fill_read`, c'est le même sens ?
> Non. Devant une fonction, `static` la limite à son fichier. Devant une variable locale, il prolonge sa durée de vie.

---

## 4. La fonction `get_next_line`

> [!question]- Explique ta fonction principale étape par étape.
> 1. Si `fd < 0` ou `BUFFER_SIZE <= 0` : `NULL`.
> 2. `fill_read` complète `static_str` en lisant le fichier.
> 3. Si elle renvoie `NULL` (erreur) : `NULL`.
> 4. `extract_lines` copie la ligne.
> 5. S'il n'y a pas de ligne (chaîne vide ou échec de `malloc`) : je libère `static_str`, je la remets à `NULL` et je renvoie `NULL`.
> 6. `keep_rest` remplace `static_str` par le surplus.
> 7. Je renvoie la ligne.

> [!question]- Qui doit libérer la ligne renvoyée ?
> L'appelant, avec `free`, à chaque appel qui ne renvoie pas `NULL`.

> [!question]- Pourquoi remettre `static_str` à `NULL` après `free` ?
> Sinon le pointeur désigne de la mémoire libérée (**dangling pointer**). Au prochain appel, je la relirais, puis je la libérerais une deuxième fois.

> [!question]- Que se passe-t-il si on rappelle la fonction après la fin du fichier ?
> `static_str` vaut `NULL`. `read` renvoie 0, `ft_strjoin` crée une chaîne vide, `extract_lines` renvoie `NULL`, et je libère la chaîne. Le résultat est `NULL`, sans fuite.

> [!question]- Et avec un fd non valide, comme `-1` ou un fd fermé ?
> `-1` est rejeté au début. Un fd positif mais fermé passe ce test, puis `read` renvoie -1 : `fill_read` libère tout et renvoie `NULL`.

---

## 5. `read` et `fill_read`

> [!question]- Que renvoie `read` ?
> Un `ssize_t` : le nombre d'octets lus (`> 0`), 0 à la fin du fichier, -1 en cas d'erreur. Elle peut lire **moins** que demandé. Je le stocke dans un `int`.

> [!question]- Pourquoi `r = 1` au départ ?
> Pour entrer dans la boucle. La valeur est ensuite remplacée par le retour de `read`.

> [!question]- Quand la boucle s'arrête-t-elle ?
> Quand `static_str` contient un `\n`, ou quand `read` renvoie 0. Une erreur fait sortir avec un `return`. Si un `\n` est déjà dans le surplus, je ne lis rien.

> [!question]- Pourquoi `BUFFER_SIZE + 1` et `local_s[r] = '\0'` ?
> `read` ne met pas de `'\0'`. Je l'ajoute après les `r` octets lus pour avoir une chaîne, d'où l'octet en plus.

> [!question]- Pourquoi tester `r == -1` avant `local_s[r] = '\0'` ?
> Sinon j'écrirais dans `local_s[-1]`, hors du bloc.

> [!question]- Pourquoi le buffer est-il sur le heap et pas `char buf[BUFFER_SIZE + 1]` ?
> Avec un très grand `BUFFER_SIZE`, comme 10000000, un tableau local peut faire déborder la stack.

> [!question]- Pourquoi libérer `stat_s` quand `read` échoue ?
> La fonction renvoie `NULL`, et ce `NULL` est rangé dans `static_str`. Sans `free` avant, l'adresse serait perdue.

> [!question]- Pourquoi, si `ft_strjoin` échoue, ne pas libérer `stat_s` dans `fill_read` ?
> `ft_strjoin` a déjà libéré son premier argument. Le refaire serait un **double free**. Je ne libère que `local_s`.

---

## 6. Extraire la ligne et garder le reste

> [!question]- Comment fonctionne `extract_lines` ?
> J'avance jusqu'au `\n` ou au `'\0'`. S'il y a un `\n`, j'avance d'un cran pour l'inclure. Puis `ft_substr(stat_s, 0, i)` copie ces `i` caractères.

> [!question]- Comment fonctionne `keep_rest` ?
> Je cherche la même coupure. S'il ne reste rien après, je libère et je renvoie `NULL`. Sinon je copie le reste, je libère l'ancienne chaîne et je renvoie la copie.

> [!question]- Pourquoi libérer l'ancienne chaîne **après** `ft_substr` ?
> `ft_substr` doit la lire pour la copier.

> [!question]- Pourquoi `free_all` accepte-t-elle `NULL` ?
> `free(NULL)` ne fait rien. Je peux donc l'utiliser pour un seul pointeur.

> [!question]- Que se passe-t-il si le `malloc` de `keep_rest` échoue ?
> La ligne courante est renvoyée, mais le surplus est perdu et `static_str` vaut `NULL`. L'appel suivant reprend plus loin dans le fichier, sans signaler l'erreur. Pas de fuite, mais c'est une limite.

---

## 7. Les fonctions utilitaires

> [!question]- Pourquoi les réécrire au lieu d'utiliser ta libft ?
> Le sujet interdit la libft dans ce projet. Les helpers vont dans `get_next_line_utils.c`.

> [!question]- Que font tes quatre fonctions ?
> - `ft_strlen` : longueur ; 0 si `NULL`.
> - `ft_strchr` : adresse de la première occurrence ; `NULL` si absente ou si la chaîne est `NULL`.
> - `ft_substr` : nouvelle chaîne de `len` caractères au maximum à partir de `start`.
> - `ft_strjoin` : nouvelle chaîne `s1 + s2`, qui libère `s1`.

> [!question]- Différence entre ton `ft_strjoin` et celui de la libft ?
> Le mien **libère `s1`**, même si son `malloc` échoue. Je peux ainsi écrire `stat_s = ft_strjoin(stat_s, local_s)` sans fuite. `s1` doit donc venir de `malloc` ou valoir `NULL`. `s2` n'est pas libéré. Si `s1` et `s2` valent `NULL`, elle renvoie `NULL`.

> [!question]- Ton `ft_strchr` se comporte-t-il comme celui de la libc ?
> Pas tout à fait : si on cherche `'\0'`, il renvoie `NULL` au lieu de l'adresse de la fin. Je ne cherche que `\n`, donc cela ne change rien ici.

> [!question]- Dans `ft_substr`, que se passe-t-il si `start` dépasse la longueur ?
> `len` passe à 0 et je renvoie une chaîne vide allouée. La boucle ne lit rien dans `s`.

---

## 8. `BUFFER_SIZE` et compilation

> [!question]- À quoi sert `-D BUFFER_SIZE=42` ?
> Il définit la macro à la compilation. Le `#ifndef` du header évite alors de la redéfinir.
> ```bash
> cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
> ```
> Le `main.c` de cette commande est un fichier de test à toi, non rendu.

> [!question]- Et sans `-D` ?
> La valeur par défaut du header s'applique : 14.

> [!question]- `BUFFER_SIZE = 1` : que se passe-t-il ?
> Un `read` par caractère. Le résultat est correct, mais lent.

> [!question]- `BUFFER_SIZE = 10000000` : que se passe-t-il ?
> J'alloue environ 10 Mo à chaque appel qui passe la validation, même si le surplus contient déjà une ligne. Puis je les libère avant de sortir de `fill_read`.

> [!question]- Quelle est la complexité sur une très longue ligne ?
> À chaque lecture, `ft_strchr` reparcourt la chaîne et `ft_strjoin` la recopie. Avec un petit buffer, le temps croît à peu près avec le **carré** de la longueur. On pourrait ne chercher le `\n` que dans le nouveau bloc et agrandir le stockage moins souvent.

> [!question]- À quoi sert `#ifndef GET_NEXT_LINE_H` ?
> C'est une protection contre la double inclusion du header.

---

## 9. Mémoire et cas limites

> [!question]- Y a-t-il une fuite si l'appelant s'arrête avant la fin du fichier ?
> Le surplus reste alloué, pointé par `static_str`. Valgrind le classe en **still reachable** : l'adresse n'est pas perdue. Mais la fonction n'offre aucun moyen de le libérer sans continuer à lire.

> [!question]- Comment as-tu vérifié les fuites ?
> ⚠️ Ne dis que tu as lancé `valgrind` que si tu l'as fait.
> `valgrind --leak-check=full --show-leak-kinds=all ./a.out`

> [!question]- Que se passe-t-il si on alterne entre deux fd ?
> Il n'y a qu'un surplus : le reste d'un fichier se mélange avec l'autre. Gérer plusieurs fd fait partie du bonus.

> [!question]- Et avec un fichier binaire ?
> Mes fonctions s'arrêtent au premier `'\0'`, donc des données sont perdues. Le sujet considère ce cas comme un comportement indéfini (à vérifier dans ton PDF).

> [!question]- Ça marche sur l'entrée standard ?
> La fonction lit le fd 0 comme les autres. Au clavier, `Ctrl+D` sur une ligne vide fait renvoyer 0 à `read`. Teste-le avant l'éval.

---

## 10. La trace à savoir refaire

`BUFFER_SIZE = 4`, fichier : `Melvil\nHello\nWorld`

| Appel | `static_str` au début | Blocs lus | `static_str` avant extraction | Renvoie | Reste |
|---|---|---|---|---|---|
| 1 | `NULL` | `Melv`, `il\nH` | `Melvil\nH` | `Melvil\n` | `H` |
| 2 | `H` | `ello`, `\nWor` | `Hello\nWor` | `Hello\n` | `Wor` |
| 3 | `Wor` | `ld`, puis 0 octet | `World` | `World` | `NULL` |
| 4 | `NULL` | 0 octet | chaîne vide | `NULL` | `NULL` |

---

## 11. Manipulations en direct

Le correcteur peut demander une petite modification. Essaie avant de déplier, puis **annule** : elle ne fait pas partie du rendu.

**Exercice 1 :** renvoyer la ligne **sans** son `\n`.

> [!example]- Solution
> Dans `extract_lines` seulement, supprimer :
> ```c
> if (stat_s[i] == '\n')
> 	i++;
> ```
> `keep_rest` ne change pas : elle doit toujours sauter le `\n`. Une ligne vide donne `""`, qui est différent de `NULL`.

**Exercice 2 :** gérer plusieurs fd (principe du bonus).

> [!example]- Solution
> Dans `get_next_line` :
> - déclarer `static char	*static_str[1024];` ;
> - ajouter `fd >= 1024` au test du début ;
> - remplacer ensuite chaque `static_str` par `static_str[fd]`.
>
> Il reste une seule variable static. La limite 1024 est un choix : un fd au-delà est refusé.

---

## 12. Questions sur tes choix

> [!question]- Pourquoi découper en trois étapes ?
> Lire, extraire, garder le reste : chaque fonction a un rôle, et reste courte pour la Norme.

> [!question]- Quelles fonctions externes utilises-tu ?
> `read`, `malloc` et `free`.

> [!question]- Comment as-tu utilisé l'IA ?
> Réponds avec **ta** réalité, la même que dans ton README s'il en parle : pour quelles tâches, et sur quelles parties du projet.

> [!question]- Qu'est-ce que tu améliorerais ?
> Accélérer les longues lignes, ne pas répéter la recherche de la coupure dans `extract_lines` et `keep_rest`, et mieux gérer l'échec de `malloc` dans `keep_rest`.

---

## 13. Flash : à réciter

| Question | Réponse |
|---|---|
| Prototype | `char *get_next_line(int fd);` |
| Retour | La ligne, ou `NULL` (fin ou erreur) |
| Le `\n` est-il inclus ? | Oui, s'il existe |
| Qui libère la ligne ? | L'appelant |
| `read` > 0 / 0 / -1 | Octets lus / fin du fichier / erreur |
| Valeur initiale d'un pointeur static | `NULL` |
| `BUFFER_SIZE` par défaut | 14 |
| Fonctions externes | `read`, `malloc`, `free` |
| Interdits | libft, `lseek`, variables globales |
| Entrée standard | fd 0 |

## Avant l'éval
- [ ] J'ai répondu à toutes les questions sans déplier
- [ ] J'ai refait la trace sur papier
- [ ] J'ai réécrit `get_next_line` et `fill_read` de tête
- [ ] J'ai fait les deux exercices, puis annulé les modifications
- [ ] J'ai retiré le `main` commenté et le `// ----` du rendu
- [ ] `norminette` et la compilation passent sur une machine de 42
- [ ] J'ai testé avec `valgrind` et sur l'entrée standard
