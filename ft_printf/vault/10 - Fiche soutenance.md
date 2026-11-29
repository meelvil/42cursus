---
tags: [ft_printf, soutenance, revision]
---

# Fiche de révision : soutenance ft_printf

Retour : [[00 - Accueil]] · Questions sans réponses : [[08 - Soutenance]]

> [!tip] Comment réviser
> Les réponses sont repliées. Lis la question, réponds **à voix haute**, puis déplie. N'apprends pas les phrases par cœur : retiens le **pourquoi**.

---

## 1. Le pitch (à savoir sans hésiter)

> `ft_printf` recode une partie de `printf`. Elle parcourt la chaîne de format, écrit les caractères normaux, et à chaque `%` lit l'argument suivant et l'affiche selon la lettre. Elle retourne le nombre de caractères écrits, ou -1 en cas d'erreur. Elle est livrée dans une bibliothèque statique, `libftprintf.a`.

## 2. La carte du projet

| Fichier | Fonctions | Rôle |
|---|---|---|
| `ft_printf.c` | `ft_printf` | Parcourt la chaîne, additionne les retours |
| `ft_format.c` | `ft_format` | Dispatcher : choisit la fonction selon la lettre |
| `ft_putchar.c` | `ft_putchar` | `%c`, `%%`, et brique de base des nombres |
| `ft_putstr.c` | `ft_putstr`, `ft_strlen` (static) | `%s` |
| `ft_putnbr.c` | `ft_putnbr` | `%d`, `%i` |
| `ft_putunsignednbr.c` | `ft_putunsignednbr` | `%u` |
| `ft_puthex.c` | `ft_lowerhex`, `ft_upperhex`, `ft_longhex` | `%x`, `%X`, partie hexa de `%p` |
| `ft_printadress.c` | `ft_printadress` | `%p` |
| `ft_printf.h` | prototypes | Inclut `<stdarg.h>` |

```
ft_printf ─┬─ caractère normal ─> ft_putchar
           └─ '%' ─> ft_format ─┬─ c, %  ─> ft_putchar
                                ├─ s     ─> ft_putstr
                                ├─ d, i  ─> ft_putnbr ─> ft_putunsignednbr
                                ├─ u     ─> ft_putunsignednbr
                                ├─ x / X ─> ft_lowerhex / ft_upperhex
                                └─ p     ─> ft_printadress ─> ft_putstr + ft_longhex
```

---

## 3. Fonctions variadiques

> [!question]- C'est quoi une fonction variadique ?
> Une fonction qui accepte un nombre variable d'arguments, notés `...`. Il faut au moins un paramètre nommé avant (ici `s`). La fonction ne connaît ni le nombre ni le type des arguments : c'est la chaîne de format qui les indique.

> [!question]- Que font `va_list`, `va_start`, `va_arg`, `va_end` ?
> - `va_list` : le type qui garde la position dans les arguments variables (un « curseur »).
> - `va_start(args, s)` : l'initialise ; les arguments variables commencent après `s`.
> - `va_arg(args, type)` : renvoie l'argument suivant, lu avec ce type, et avance.
> - `va_end(args)` : termine l'utilisation. Chaque `va_start` doit avoir son `va_end`.
>
> Ce sont des macros de `<stdarg.h>`.

> [!question]- Et `va_copy` ?
> Elle duplique une `va_list` pour pouvoir relire les arguments. Elle est autorisée, mais je n'en ai pas besoin : je ne lis chaque argument qu'une fois.

> [!question]- Pourquoi passer `va_list *` à `ft_format` ?
> Pour que `ft_format` et `ft_printf` travaillent sur la même `va_list`. Si on la passe par valeur et que la fonction appelée fait `va_arg`, le standard dit que sa valeur dans l'appelant devient **indéterminée**. Selon la machine, ça peut sembler marcher ou relire le même argument. Le pointeur est la solution portable. Dans `ft_format`, on écrit donc `va_arg(*args, ...)`.

> [!question]- Pourquoi `va_arg(*args, int)` pour `%c`, et pas `char` ?
> À cause des **promotions par défaut** : dans les `...`, un `char` ou un `short` est converti en `int` (et un `float` en `double`). Demander un `char` à `va_arg` est un comportement indéfini. `ft_putchar` reconvertit ensuite en `char`.

> [!question]- Que se passe-t-il s'il manque un argument, ou si le type est faux ?
> Comportement indéfini. `va_arg` ne peut rien vérifier. Le vrai `printf` ne le peut pas non plus à l'exécution ; c'est le compilateur qui prévient pour `printf`.

---

## 4. La boucle `ft_printf`

> [!question]- Explique ta boucle ligne par ligne.
> - `i = -1` puis `while (s[++i])` : `i` avance avant chaque test, donc on commence à 0.
> - Si `s[i] != '%'`, j'écris le caractère avec `ft_putchar`.
> - Sinon `s[i++]` avance sur la lettre, et `ft_format` la traite.
> - `r` contient le retour. S'il vaut -1, `count = -1` et `break`. Sinon `count += r`.
> - `va_end`, puis `return (count)`.

> [!question]- Pourquoi `else if (s[i++])` ? Piège classique.
> Quand on arrive là, `s[i]` vaut forcément `'%'` : la condition est donc toujours vraie. `i++` est un **post-incrément** : on teste l'ancienne valeur (`'%'`), puis `i` avance. Dans `ft_format`, `s[i]` est alors la lettre qui suit.
> Conséquence : `r` reçoit toujours une valeur, soit dans le `if`, soit dans le `else if`. Un simple `else` avec `i++` à l'intérieur serait plus lisible.

> [!question]- Que se passe-t-il avec `ft_printf("abc%")` ?
> `abc` est écrit. Au `%`, `i` avance sur le `'\0'`. `ft_format` ne le reconnaît pas et renvoie -1, donc `break`. La fonction retourne -1.
> Le `break` est important : sans lui, `++i` dépasserait la fin de la chaîne.

> [!question]- Et une conversion inconnue, comme `%k` ?
> `ft_format` renvoie -1 et `ft_printf` retourne -1. Ce qui précède est déjà affiché. Le standard laisse ce cas indéfini : c'est mon choix, et le vrai `printf` de la glibc peut se comporter autrement.

> [!question]- Et `ft_printf(NULL)` ?
> Le test `if (!s)` retourne -1 avant `va_start`, donc pas de segfault et pas de `va_end` oublié.

> [!question]- Pourquoi `va_end` après le `break` et pas un `return` direct ?
> Pour passer par `va_end` dans tous les cas où `va_start` a été appelé.

---

## 5. `write` et la valeur de retour

> [!question]- Explique `write(1, &c, 1)`.
> `write(fd, adresse, nombre_d_octets)`. `1` est la sortie standard. `&c` est l'adresse du caractère. `1` est le nombre d'octets. Elle retourne le nombre d'octets écrits, ou -1 en cas d'erreur. Son type de retour est `ssize_t`.

> [!question]- Pourquoi `write` et pas `printf` ou `putchar` ?
> Ils ne font pas partie des fonctions autorisées. `write` est un appel système, sans tampon côté bibliothèque. Le vrai `printf` a un tampon : si on mélange les deux dans un test, l'ordre d'affichage peut changer (d'où `fflush(stdout)`).

> [!question]- Que se passe-t-il si `write` échoue ?
> La fonction renvoie -1. Chaque fonction qui enchaîne des écritures teste le retour et propage le -1 jusqu'à `ft_printf`, qui s'arrête et retourne -1.

> [!question]- Comment le vérifier devant le correcteur ?
> Fermer la sortie avec `close(1);` puis afficher le retour de `ft_printf` sur la sortie d'erreur, avec `fprintf(stderr, ...)` : il doit valoir -1.

> [!question]- Pourquoi tester entre deux écritures au lieu d'additionner directement ?
> Si on additionne `-1 + 3`, on obtient 2 : l'erreur disparaît.

> [!question]- Une limite de ta gestion de `write` ?
> `write` peut écrire **moins** d'octets que demandé. Je ne relance pas l'écriture du reste : `ft_putstr` renvoie le nombre réellement écrit.

---

## 6. Chaînes et caractères

> [!question]- Comment fonctionne `ft_putstr` ?
> Si le pointeur est `NULL`, elle écrit `(null)` (6 caractères), comme la glibc. Sinon elle calcule la longueur avec `ft_strlen` et fait un seul `write`.

> [!question]- Pourquoi `ft_strlen` est-elle `static` ?
> Elle n'est visible que dans `ft_putstr.c`. Pas de conflit avec une autre fonction `ft_strlen` au moment de lier, et pas besoin de la mettre dans le header.

> [!question]- As-tu utilisé ta libft ?
> Non. J'avais seulement besoin de quelques petites fonctions, écrites dans le projet.

> [!question]- Que fait `%c` avec la valeur 0 ?
> Il écrit un octet nul et compte 1 caractère, comme `printf`. On ne le voit pas à l'écran (`cat -v` l'affiche `^@`).

---

## 7. Les nombres

> [!question]- Comment affiches-tu un nombre ?
> Par récursion. `n % base` donne le **dernier** chiffre, `n / base` donne le reste. Je traite d'abord `n / base`, puis j'écris le dernier chiffre : les chiffres sortent dans le bon ordre. Le cas de base est `n < base` : un seul chiffre. `n = 0` tombe dans ce cas et affiche `0`.

> [!question]- Pourquoi `n + '0'` ?
> Les chiffres se suivent dans la table des caractères. `'0'` vaut 48, donc `7 + '0'` donne `'7'`.

> [!question]- Pourquoi la récursion plutôt qu'un tampon ?
> Pas de tableau à remplir à l'envers et pas de `malloc`. La profondeur est petite : 10 appels au maximum pour un `unsigned int` en base 10, 8 en base 16, 16 pour un `unsigned long` de 64 bits en base 16. Le prix : un `write` par chiffre.

> [!question]- Comment gères-tu `INT_MIN` ?
> `INT_MIN` vaut -2147483648, mais `INT_MAX` vaut 2147483647 : son opposé ne tient pas dans un `int`. Je copie `n` dans un `long`, j'écris `-`, j'inverse le `long`, puis je le passe à `ft_putunsignednbr` en `unsigned int`.
> Précision : ça repose sur un `long` de 64 bits, comme sous Linux 64 bits. Le standard garantit seulement 32 bits minimum pour `long`.

> [!question]- Que donne `%u` avec -1 ?
> 4294967295 avec un `unsigned int` de 32 bits. La conversion ajoute 2³² à la valeur.

> [!question]- Comment fonctionne la conversion hexadécimale ?
> La chaîne `"0123456789abcdef"` sert de table : le chiffre de valeur 12 est à l'index 12, soit `c`. Pour `%X`, la table est en majuscules.

> [!question]- Pourquoi trois fonctions hexa ? N'est-ce pas répétitif ?
> `ft_lowerhex` et `ft_upperhex` diffèrent par la table. `ft_longhex` prend un `unsigned long`, nécessaire pour les adresses. Oui, il y a de la répétition : on pourrait faire une seule fonction avec un `unsigned long` et la table en paramètre. J'ai gardé des fonctions séparées, simples à lire et à tester.

### Trace à savoir refaire : `ft_lowerhex(348)`

| Appel | `n / 16` | `n % 16` | Ce qui s'écrit (au retour) |
|---|---|---|---|
| `ft_lowerhex(348)` | 21 | 12 | `c` en 3e |
| `ft_lowerhex(21)` | 1 | 5 | `5` en 2e |
| `ft_lowerhex(1)` | cas de base | | `1` en 1er |

Résultat : `15c`, retour 3.

### Autre trace : `ft_printf("a%d", -42)`
`a` (1) puis `ft_format('d')` → `ft_putnbr(-42)` → `-` (1) + `ft_putunsignednbr(42)` (2). Résultat : `a-42`, retour 4.

---

## 8. `%p`

> [!question]- Comment affiches-tu une adresse ?
> Si le pointeur est `NULL`, j'écris `(nil)`. Sinon j'écris `0x`, je convertis le pointeur en `unsigned long` et je l'affiche avec `ft_longhex`. Je retourne la somme des deux longueurs.

> [!question]- Pourquoi `unsigned long` et pas `unsigned int` ?
> Sous Linux 64 bits, un pointeur et un `unsigned long` font 8 octets, un `unsigned int` 4. Avec un `unsigned int`, on perdrait la moitié haute de l'adresse. Cette égalité de taille n'est pas vraie sur tous les systèmes.

> [!question]- Pourquoi `(nil)` ?
> C'est ce qu'affiche la glibc sous Linux. macOS affiche `0x0`.

---

## 9. Makefile et bibliothèque

> [!question]- C'est quoi `libftprintf.a` ?
> Une bibliothèque statique : une archive de fichiers `.o`. À l'édition de liens, le code nécessaire est copié dans l'exécutable.

> [!question]- Que signifie `ar rcs` ?
> `r` : ajoute ou remplace les objets. `c` : crée l'archive sans message. `s` : écrit l'index des symboles.

> [!question]- Que veulent dire `$@`, `$<`, `$^` ?
> `$@` : la cible. `$<` : la première dépendance. `$^` : toutes les dépendances.

> [!question]- C'est quoi le relink, et comment l'évites-tu ?
> C'est reconstruire alors que rien n'a changé. `make` compare les dates : `$(NAME)` dépend des `.o`, et chaque `.o` dépend de son `.c`, de `ft_printf.h` et du `Makefile`. Si rien n'est plus récent, il ne fait rien. Pour le montrer : lancer `make` deux fois.

> [!question]- À quoi servent `-MMD` et `-include $(DEPS)` ?
> `-MMD` génère un fichier `.d` qui liste les headers utilisés par chaque `.c`. `-include` les charge, et le `-` évite une erreur s'ils n'existent pas encore. Ici c'est un peu redondant, puisque la règle cite déjà `ft_printf.h`.

> [!question]- À quoi sert `.PHONY` ?
> À dire que `all`, `clean`, `fclean`, `re` ne sont pas des fichiers. Sans ça, un fichier nommé `clean` empêcherait la règle de s'exécuter.

> [!question]- Différence entre `clean`, `fclean`, `re` ?
> `clean` supprime les `.o` et `.d`. `fclean` fait `clean` et supprime `libftprintf.a`. `re` fait `fclean` puis `all`.

> [!question]- Que font `-Wall -Wextra -Werror` ?
> Les deux premiers activent des avertissements, `-Werror` les transforme en erreurs.

> [!question]- À quoi sert `#ifndef FT_PRINTF_H` ?
> C'est une protection contre la double inclusion du header.

> [!question]- Comment as-tu vérifié les fuites mémoire ?
> Mon code n'appelle jamais `malloc`, il n'a donc rien à libérer.
> ⚠️ Ne dis que tu as lancé `valgrind` que si tu l'as fait. Pour le faire sous Linux : `valgrind --leak-check=full ./test`.

---

## 10. Manipulation en direct : ajouter une conversion

Le correcteur peut demander une petite modification. La méthode :
1. Écrire la fonction (elle retourne le nombre de caractères, ou -1).
2. Ajouter son prototype dans `ft_printf.h`.
3. Ajouter le fichier dans `SOURCES` si c'est un nouveau fichier.
4. Ajouter le test de la lettre dans `ft_format`, avec le bon type pour `va_arg`.

**Entraînement :** ajoute `%b` (un `unsigned int` en binaire). Essaie avant de déplier, puis annule ta modification : elle ne fait pas partie du rendu.

> [!example]- Solution
> ```c
> int	ft_putbinary(unsigned int n)
> {
> 	int	x;
> 	int	y;
>
> 	if (n < 2)
> 		return (ft_putchar(n + '0'));
> 	x = ft_putbinary(n / 2);
> 	if (x == -1)
> 		return (-1);
> 	y = ft_putchar(n % 2 + '0');
> 	if (y == -1)
> 		return (-1);
> 	return (x + y);
> }
> ```
> Dans `ft_format` :
> ```c
> if (c == 'b')
> 	return (ft_putbinary(va_arg(*args, unsigned int)));
> ```

---

## 11. Questions sur tes choix

> [!question]- Pourquoi des `if` et pas un `switch` ?
> La Norme de 42 interdit le `switch`. Vérifie avec la version de la Norme que tu as.

> [!question]- Pourquoi une fonction par type ?
> Chaque fonction a un seul rôle, reste courte pour la Norme et se teste seule.

> [!question]- Pourquoi des triples parenthèses sur `ft_putchar('%')` ?
> Elles ne servent à rien : une seule paire après `return` suffit. Si tu les as enlevées avant le rendu, ignore cette question.

> [!question]- Comment as-tu utilisé l'IA ?
> Réponds avec **ta** réalité, la même que dans la section « AI usage » du README : pour quelles tâches, et sur quelles parties du projet.

> [!question]- Qu'est-ce que tu améliorerais ?
> Regrouper les trois fonctions hexa, remplacer `else if (s[i++])` par une forme plus lisible, relancer `write` après une écriture partielle. Les bonus (flags et largeur) ne sont pas faits.

---

## 12. Flash : à réciter

| Question | Réponse |
|---|---|
| Retour de `ft_printf` | Nombre de caractères écrits, ou -1 |
| Type `va_arg` pour `%c` | `int` |
| Pour `%s` | `char *` |
| Pour `%p` | `void *` |
| Pour `%d` / `%i` | `int` |
| Pour `%u` `%x` `%X` | `unsigned int` |
| Pour `%%` | Aucun argument lu |
| `%s` avec `NULL` | `(null)`, retour 6 |
| `%p` avec `NULL` | `(nil)`, retour 5 |
| `INT_MIN` / `INT_MAX` | -2147483648 / 2147483647 |
| `UINT_MAX` | 4294967295 |
| Sortie standard | fd 1 |
| Fonctions externes utilisées | `write`, `va_start`, `va_arg`, `va_end` |

## Avant l'éval
- [ ] J'ai répondu à toutes les questions sans déplier
- [ ] J'ai refait les deux traces sur papier
- [ ] J'ai réécrit `ft_printf` et `ft_putunsignednbr` de tête
- [ ] J'ai fait l'exercice `%b`, puis annulé la modification
- [ ] `norminette` et `make re` passent sur une machine de 42
