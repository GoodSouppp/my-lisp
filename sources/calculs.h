#ifndef CALCULS_H
#define CALCULS_H
#include"tab_symbols.h"
#include "affichage.h"

/* Création de valeurs */
Value un_int(int val);
Value un_float(double val);
Value un_bool(boolean val);

/* Opérations arithmétiques */
Value Somme(Value a, Value b);
Value Soustrait(Value a, Value b);
Value Multi(Value a, Value b);
Value Divise(Value a, Value b);
Value Pouissance(Value a, Value b);

/* Fonctions mathématiques (exp, log, cos, sin, sqrt) */
Value Appliquer_fonct_val(int code_fonct, Value a);

/* Gestion des listes */
Value Appliquer_fonct(int code_fonct, Value liste);

/* Comparaisons et logique booléenne */
Value Comparer(int op, Value a, Value b);
Value gerer_et(Value a, Value b);
Value gerer_ou(Value a, Value b);
Value gerer_not(Value a);




#endif
