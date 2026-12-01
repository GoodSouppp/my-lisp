#include "calculs.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

Value un_int(int val){
    Value v;
    v.type.kind = T_INT;
    v.as.i = val;
    v.type.TypeListe = T_VIDE;
    return v;
}

Value un_float(double val){
    Value v;
    v.type.kind = T_DOUBLE;
    v.as.d = val;
    v.type.TypeListe = T_VIDE;
    return v;
}

Value un_bool(boolean val){
    Value v;
    v.type.kind = T_BOOL;
    v.as.b = val;
    v.type.TypeListe = T_VIDE;
    return v;
}

Value Somme(Value a, Value b){//Tous les commentaires de cette fonction sont valables pour celes d'après
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;
    

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {//verif value valide
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (type_compatible(&a.type, &b.type) && a.type.kind != T_BOOL && a.type.kind != T_LIST) {//somme de int/doubles
        if (a.type.kind == T_DOUBLE && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = a.as.d + b.as.d;
        else if (a.type.kind == T_DOUBLE && b.type.kind == T_INT) res.type.kind = T_DOUBLE, res.as.d = a.as.d + b.as.i;
        else if (a.type.kind == T_INT && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = b.as.d + a.as.i;
        else if (a.type.kind == T_INT && b.type.kind == T_INT) res.type.kind = T_INT, res.as.i = b.as.i + a.as.i;
        else message_erreur_semantique("Erreur : somme impossible");
    }
    else if (a.type.kind == T_LIST && b.type.kind == T_LIST) {//Concaténation de deux listes
        Value res = creer_liste(a.as.l->vals[0]);
        for (int i = 1; i < a.as.l->len; i++) res = ajouter_liste(res, a.as.l->vals[i]);
        for (int i = 0; i < b.as.l->len; i++) res = ajouter_liste(res, b.as.l->vals[i]);//libérations values temporaires maintenant inutiles
        
    }
    else {
        message_erreur_semantique("Erreur somme impossible");
        
    }
    liberer_val_t(a);
    liberer_val_t(b);
    return res;
}

Value Soustrait(Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (type_compatible(&a.type, &b.type) && a.type.kind != T_BOOL && a.type.kind != T_LIST) {
        if (a.type.kind == T_DOUBLE && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = a.as.d - b.as.d;
        else if (a.type.kind == T_DOUBLE && b.type.kind == T_INT) res.type.kind = T_DOUBLE, res.as.d = a.as.d - b.as.i;
        else if (a.type.kind == T_INT && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = a.as.i - b.as.d;
        else if (a.type.kind == T_INT && b.type.kind == T_INT) res.type.kind = T_INT, res.as.i = a.as.i - b.as.i;
        else message_erreur_semantique("Erreur : soustraction impossible");
    }
    else {
        message_erreur_semantique("Erreur soustraction impossible");
    }
    liberer_val_t(a);
    liberer_val_t(b);
    return res;
}

Value Multi(Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (type_compatible(&a.type, &b.type) && a.type.kind != T_BOOL && a.type.kind != T_LIST) {
        if (a.type.kind == T_DOUBLE && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = a.as.d * b.as.d;
        else if (a.type.kind == T_DOUBLE && b.type.kind == T_INT) res.type.kind = T_DOUBLE, res.as.d = a.as.d * b.as.i;
        else if (a.type.kind == T_INT && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = b.as.d * a.as.i;
        else if (a.type.kind == T_INT && b.type.kind == T_INT) res.type.kind = T_INT, res.as.i = b.as.i * a.as.i;
        else message_erreur_semantique("Erreur : multiplication impossible");
    }
    else {
        message_erreur_semantique("Erreur Multiplication impossible");
    }
    liberer_val_t(a);
    liberer_val_t(b);
    return res;
}

Value Divise(Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (b.type.kind == T_DOUBLE) {
        if (b.as.d == 0.0) {
            message_erreur_semantique("Erreur division par 0");
            liberer_val_t(a);
            liberer_val_t(b);
            return res;
        }
    }
    else if (b.type.kind == T_INT) {
        if (b.as.i == 0) {
            message_erreur_semantique("Erreur division par 0");
            liberer_val_t(a);
            liberer_val_t(b);
            return res;
        }
    }
    if (type_compatible(&a.type, &b.type) && a.type.kind != T_BOOL && a.type.kind != T_LIST) {
        if (a.type.kind == T_DOUBLE && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = a.as.d / b.as.d;
        else if (a.type.kind == T_DOUBLE && b.type.kind == T_INT) res.type.kind = T_DOUBLE, res.as.d = a.as.d / b.as.i;
        else if (a.type.kind == T_INT && b.type.kind == T_DOUBLE) res.type.kind = T_DOUBLE, res.as.d = a.as.i / b.as.d;
        else if (a.type.kind == T_INT && b.type.kind == T_INT) res.type.kind = T_INT, res.as.i = a.as.i / b.as.i;
        else message_erreur_semantique("Erreur : Division impossible");
    }
    else {
        message_erreur_semantique("Erreur division impossible");
    }
    liberer_val_t(a);
    liberer_val_t(b);
    return res;
}

Value Pouissance(Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;
    int t;

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (b.type.kind != T_INT || a.type.kind == T_BOOL || a.type.kind == T_LIST || a.type.kind == T_ERROR) {
        message_erreur_semantique("La puissance ne peut être différent de INT");
    }
    else {
        res.type.kind = a.type.kind;
        if (a.type.kind == T_INT) {
            t = 1;
            res.as.i = a.as.i;
        }
        else {
            t = 0;
            res.as.d = a.as.d;
        }
        for (int i = 0; i < b.as.i - 1; i++) {
            if (t) res = Multi(res, a);
            else res = Multi(res, a);
        }
    }
    liberer_val_t(a);
    liberer_val_t(b);
    return res;
}

Value Appliquer_fonct_val(int code_fonct, Value a){
    Value res;
    res.type.kind = T_DOUBLE;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR) {
        liberer_val_t(a);
        res.type.kind = T_ERROR;
        return res;
    }

    if (a.type.kind == T_BOOL || a.type.kind == T_LIST) {
        message_erreur_semantique("Application d'une fonction impossible sur le type donné");
        liberer_val_t(a);
        res.type.kind = T_ERROR;
        return res;
    }

    double val = (a.type.kind == T_INT) ? (double)a.as.i : a.as.d; //on convertit en double ou pas besoin

    switch (code_fonct) { //test pour chaque code de fonction afin de trouver la bonne
        case 1: // FEXP
            res.as.d = exp(val);
            break;
        case 2: // FLOG
            if (val <= 0) {
                message_erreur_semantique("Erreur : logarithme d'un nombre <= 0");
                res.type.kind = T_ERROR;
            } else {
                res.as.d = log(val);
            }
            break;
        case 3: // FCOS
            res.as.d = cos(val);
            break;
        case 4: // FSIN
            res.as.d = sin(val);
            break;
        case 5: // FSQRT
            if (val < 0) {
                message_erreur_semantique("Erreur : racine carrée d'un nombre négatif");
                res.type.kind = T_ERROR;
            } else {
                res.as.d = sqrt(val);
            }
            break;
        default:
            res.type.kind = T_ERROR;
            break;
    }

    liberer_val_t(a);
    return res;
}

Value Appliquer_fonct(int code_fonct, Value liste){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;
    int etat;

    if (liste.type.kind == T_ERROR) {
        return res;
    }
    if (code_fonct < 0 || code_fonct > 1) { //valeur binaire car 2 possibilités
        message_erreur_semantique("La fonction n'est pas reconnue");
        liberer_val_t(liste);
        return res;
    }
    if (liste.type.kind != T_LIST || liste.as.l == NULL) {
        message_erreur_semantique("Erreur : la fonction attend une liste");
        liberer_val_t(liste);
        return res;
    }
    if (code_fonct) { // 1 = sum
        if (liste.as.l->elt.kind == T_BOOL || liste.as.l->elt.kind == T_LIST) {
            message_erreur_semantique("Erreur : sum impossible sur ce type de liste");
            liberer_val_t(liste);
            return res;
        }
        res.type.kind = liste.as.l->elt.kind;
        if (res.type.kind == T_INT) res.as.i = 0, etat = 1;
        else res.as.d = 0, etat = 0;
        for (int i = 0; i < liste.as.l->len; i++) {
            if (etat) {
                res.as.i += liste.as.l->vals[i].as.i;
            }
            else {
                if (mode_coercitif) {
                    if (liste.as.l->vals[i].type.kind == T_DOUBLE) {
                        res.as.d += liste.as.l->vals[i].as.d;
                    }
                    else {
                        res.as.d += liste.as.l->vals[i].as.i;
                    }
                }
                else {
                    res.as.d += liste.as.l->vals[i].as.d;
                }
            }
        }
    }
    else { //0 = len
        res.type.kind = T_INT;
        res.as.i = liste.as.l->len;
    }

    liberer_val_t(liste);
    return res;
}

Value Comparer(int expr, Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;
    //verifications
    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }

    if (!type_compatible(&a.type, &b.type)) {
        message_erreur_semantique("Types incompatibles");
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (a.type.kind == T_LIST || b.type.kind == T_LIST) {
        message_erreur_semantique("La comparaison de listes n'est pas possible");
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    res.type.kind = T_BOOL;
    switch (expr) {
        case 1: // test =
            if (type_equal(&a.type, &b.type)) {
                if (a.type.kind == T_BOOL) {
                    if (a.as.b == b.as.b) res.as.b = True;
                    else res.as.b = False;
                }
                else if (a.type.kind == T_INT) {
                    if (a.as.i == b.as.i) res.as.b = True;
                    else res.as.b = False;
                }
                else {
                    if (a.as.d == b.as.d) res.as.b = True;
                    else res.as.b = False;
                }
            }
            else if (a.type.kind == T_INT) {
                if (a.as.i == b.as.d) res.as.b = True;
                else res.as.b = False;
            }
            else {
                if (a.as.d == b.as.i) res.as.b = True;
                else res.as.b = False;
            }
            break;
        case 2: // !=
            if (type_equal(&a.type, &b.type)) {
                if (a.type.kind == T_BOOL) {
                    if (a.as.b != b.as.b) res.as.b = True;
                    else res.as.b = False;
                }
                else if (a.type.kind == T_INT) {
                    if (a.as.i != b.as.i) res.as.b = True;
                    else res.as.b = False;
                }
                else {
                    if (a.as.d != b.as.d) res.as.b = True;
                    else res.as.b = False;
                }
            }
            else if (a.type.kind == T_INT) {
                if (a.as.i != b.as.d) res.as.b = True;
                else res.as.b = False;
            }
            else {
                if (a.as.d != b.as.i) res.as.b = True;
                else res.as.b = False;
            }
            break;
        case 3: // <
            if (type_equal(&a.type, &b.type)) {
                if (a.type.kind == T_BOOL) {
                    message_erreur_semantique("Les booléens ne se comparent qu'avec = et !=");
                    res.type.kind = T_ERROR;
                }
                else if (a.type.kind == T_INT) {
                    if (a.as.i < b.as.i) res.as.b = True;
                    else res.as.b = False;
                }
                else {
                    if (a.as.d < b.as.d) res.as.b = True;
                    else res.as.b = False;
                }
            }
            else if (a.type.kind == T_INT) {
                if (a.as.i < b.as.d) res.as.b = True;
                else res.as.b = False;
            }
            else {
                if (a.as.d < b.as.i) res.as.b = True;
                else res.as.b = False;
            }
            break;
        case 4: // >
            if (type_equal(&a.type, &b.type)) {
                if (a.type.kind == T_BOOL) {
                    message_erreur_semantique("Les booléens ne se comparent qu'avec = et !=");
                    res.type.kind = T_ERROR;
                }
                else if (a.type.kind == T_INT) {
                    if (a.as.i > b.as.i) res.as.b = True;
                    else res.as.b = False;
                }
                else {
                    if (a.as.d > b.as.d) res.as.b = True;
                    else res.as.b = False;
                }
            }
            else if (a.type.kind == T_INT) {
                if (a.as.i > b.as.d) res.as.b = True;
                else res.as.b = False;
            }
            else {
                if (a.as.d > b.as.i) res.as.b = True;
                else res.as.b = False;
            }
            break;
        case 5: // <=
            if (type_equal(&a.type, &b.type)) {
                if (a.type.kind == T_BOOL) {
                    message_erreur_semantique("Les booléens ne se comparent qu'avec = et !=");
                    res.type.kind = T_ERROR;
                }
                else if (a.type.kind == T_INT) {
                    if (a.as.i <= b.as.i) res.as.b = True;
                    else res.as.b = False;
                }
                else {
                    if (a.as.d <= b.as.d) res.as.b = True;
                    else res.as.b = False;
                }
            }
            else if (a.type.kind == T_INT) {
                if (a.as.i <= b.as.d) res.as.b = True;
                else res.as.b = False;
            }
            else {
                if (a.as.d <= b.as.i) res.as.b = True;
                else res.as.b = False;
            }
            break;
        case 6: // >=
            if (type_equal(&a.type, &b.type)) {
                if (a.type.kind == T_BOOL) {
                    message_erreur_semantique("Les booléens ne se comparent qu'avec = et !=");
                    res.type.kind = T_ERROR;
                }
                else if (a.type.kind == T_INT) {
                    if (a.as.i >= b.as.i) res.as.b = True;
                    else res.as.b = False;
                }
                else {
                    if (a.as.d >= b.as.d) res.as.b = True;
                    else res.as.b = False;
                }
            }
            else if (a.type.kind == T_INT) {
                if (a.as.i >= b.as.d) res.as.b = True;
                else res.as.b = False;
            }
            else {
                if (a.as.d >= b.as.i) res.as.b = True;
                else res.as.b = False;
            }
            break;
        default:
            message_erreur_semantique("Opérateur de comparaison inconnu");
            res.type.kind = T_ERROR;
    }
    liberer_val_t(a);
    liberer_val_t(b);
    return res;
}

Value gerer_et(Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (a.type.kind != T_BOOL || b.type.kind != T_BOOL) {
        message_erreur_semantique("'and' attend des booleens");
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    res.type.kind = T_BOOL;
    if (a.as.b == True && b.as.b == True) res.as.b = True; //test ici
    else res.as.b = False;
    return res;
}

Value gerer_ou(Value a, Value b){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR || b.type.kind == T_ERROR) {
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    if (a.type.kind != T_BOOL || b.type.kind != T_BOOL) {
        message_erreur_semantique("'or' attend des booleens");
        liberer_val_t(a);
        liberer_val_t(b);
        return res;
    }
    res.type.kind = T_BOOL;
    if (a.as.b == True || b.as.b == True) res.as.b = True; //test ici
    else res.as.b = False;
    return res;
}

Value gerer_not(Value a){
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_VIDE;

    if (a.type.kind == T_ERROR) {
        liberer_val_t(a);
        return res;
    }
    if (a.type.kind != T_BOOL) {
        message_erreur_semantique("'not' attend des booleens"); //test ici
        liberer_val_t(a);
        return res;
    }
    res.type.kind = T_BOOL;
    if (a.as.b == True) res.as.b = False;
    else res.as.b = True;
    return res;
}