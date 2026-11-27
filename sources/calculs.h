#ifndef CALCULS_H
#define CALCULS_H
#include"tab_symbols.h"
#include "affichage.h"

// Création de valeurs Value
Value un_int(int val);
Value un_float(double val);
Value un_bool(boolean val);

// Opérations sur des valeurs 
Value Somme(Value a, Value b);
Value Soustrait(Value a, Value b);
Value Multi(Value a, Value b);
Value Divise(Value a, Value b);
Value Pouissance(Value a, Value b);

//Opérations sur des valeurs, à l'aide d'une fonction ( EXP, LOG...)
Value Appliquer_fonct_val(int code_fonct, Value a);

//Application de fonctions sur les listes ( SUM et LEN )
Value Appliquer_fonct(int code_fonct, Value liste);

//Opérations logiques
Value Comparer(int op, Value a, Value b);
Value gerer_et(Value a, Value b);
Value gerer_ou(Value a, Value b);
Value gerer_not(Value a);




#endif
