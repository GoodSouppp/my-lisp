# Interpréteur my_lips - Compilation

Ce projet est un interpréteur interactif dans le terminal fait en **C**, **Flex** pour l'aspect lexicale et **Bison** pour l'aspect syntaxique. Il permet d'évaluer des expressions mathématiques et logiques en notation préfixée, de manipuler des listes typées et de gérer des variables avec différents niveaux de mutabilité et de coercition de types.

## Fonctionnalités principales

* **Types pris en charge par le programme :**
  * int : Un entier
  * double : Un nombre flottant ( dont la précision à l'affichage est de 2 valeurs après la virgules )
  * bool : Un boolean (True/true | False/false).
  * list : Une liste (d'entiers, de flottants, les 2 si mode coercitif ou juste des booleans)
  * ( NB - Le type d'une Value ( ma structure qui stock les valeurs ) est soit déclarée explicitement, soit déterminée par le programme )


* **Modes de typage :**
  * **Mode coercitif (par défaut) :** Conversion implicite entre `int` et `double` lors des opérations, affectations et ajouts dans les listes.
  * **Mode strict :** Désactive la coercition automatique (activable au lancement)
  * **TypeConst :** La variable ne pourra pas changer de type à l'avenir
  * **Const :** La valeur de la variable ne pourra pas changer à l'avenir

* **Notation :**
  * Opérateurs classiques : +, -, *, /, ^ - Les opérateurs + et * acceptent ( +|* 1 2 3 4 ) pour tous les additionner|multiplier entre eux
  * Opérateurs de comparaison : =, !=, <, >, <=, >=
  * Opérateurs logiques : and, or, not (and et or acceptent plusieurs arguments, de la même manière que + et * mais avec des booleans)
  * Fonctions mathématiques : exp, log, cos, sin, sqrt
  * Fonctions sur les listes : list (création), sum (somme des éléments), len (longueur) (A noter que (+ liste1 liste2) va sommer tous les éléments des deux listes deux à deux pour en faire une nouvelle liste)

* **Commandes interactives :**
  * symbols : Affiche le tableau formaté de toutes les variables en mémoire (Identifiant, Type, Valeur)
  * delete <id> : Supprime une variable de la table des symboles et libère sa mémoire
  * quit : Ferme le processus en libérant la mémoire

## Architecture du projet

Tous les fichiers .c, .h, lexer et parser sont dans un répertoire sources, ne laissant que le Makefile et l'exécutable dans le répertoire d'origine

```text
.
├── Makefile
├── my-lisp                  # Exécutable
└── sources/
    ├── lexer.l              # Règles lexicales (Flex)
    ├── parser.y             # Grammaire et boucle (Bison)
    ├── types.h / types.c    # Structures de données et compatibilité de types
    ├── tab_symbols.h / .c   # Table des symboles (liste doublement chaînée non circulaire) et listes
    ├── calculs.h / .c       # Opérations arithmétiques, logiques et fonctions maths
    └── affichage.h / .c     # Ecriture d'erreurs sémantiques, affichage des variables
```

## Compilation et Exécution

### Prérequis
* Compilateur C gcc
* make, flex et bison

### Compilation via le Makefile

Dans le répertoire d'origine :

```bash
make
```

Pour nettoyer les fichiers objets, les fichiers générés par Flex/Bison et l'exécutable :

```bash
make clean
```

### Lancement

* **En mode coercitif (activé par défault) :**
  ```bash
  ./my-lisp
  ```

* **En mode non coercitif (sans conversion `int`/`double` et pas de liste à plusieurs types) :**
  ```bash
  ./my-lisp 0
  ```

## Exemple d'utilisation tiré de mon terminal

```lisp
./my-lisp
>> int a = 10
10
>> double b = (+ a 5.5 2)
17.50
>> const pi = 3.14159
3.14
>> typeconst x = 42
42
>> x = 100
100
>> list ma_liste = (list 1 2 3 4)
[1, 2, 3, 4]
>> (sum ma_liste)
10
>> (and (< a 20) (= (len ma_liste) 4))
True 
>> symbols

+-----------------------------------------+
| Identifiant | Type    | Valeur          |
+-----------------------------------------+
| a           | int     | 10              |
| b           | double  | 17.50           |
| pi          | double  | 3.14            |
| x           | int     | 100             |
| ma_liste    | list    | [1, 2, 3, 4]    |
+-----------------------------------------+

>> delete a
Entrée 'a' supprimée.
>> quit
Au revoir !
```

## Gestion des erreurs

L'interpréteur distingue trois niveaux d'erreurs et n'affiche qu'une erreur grâce au type `T_ERROR` donné à une Value problématique :

1. **Erreurs lexicales (`[Lexicale]`) :** Caractères invalides, dépassement de capacité des entiers (`INT_MAX`), identifiants mal formés, géré par lexer
2. **Erreurs syntaxiques (`[Syntaxique]`) :** Parenthèses manquantes, mauvaise structure d'expression, géré par bison
3. **Erreurs sémantiques (`[ Erreur Semantique ]`) :** Division par zéro, racine carrée ou logarithme d'un nombre invalide, modification d'une constante, incompatibilité de types ou variable non déclarée, géré par les .c

## Auteur

* **Réalisé par :** [Maël Berdiel]
* **Formation :** [Licence 3 Informatique — Université Jean Monnet, Saint-Étienne]
* **Cadre :** [Projet de Compilation — Année universitaire 2026-2027]