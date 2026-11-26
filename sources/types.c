#include "types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



void types_init(void) { /* singletons déjà initialisés statiquement */ }

/* Attention : buffer statique -> à n'utiliser que pour l'affichage. */
const char *type_to_string(Type *t) {
    if (!t) return "?";
    switch (t->kind) {
    case T_ERROR:  return "<error>";
    case T_BOOL: return "bool";
    case T_INT: return "int";
    case T_DOUBLE: return "double";
    case T_LIST: return "liste";
    case T_VIDE: return "vide";
    }
    return "?";
}

int type_equal(Type *a, Type *b) {
    if (a == b) return 1;
    if (!a || !b) return 0;
    if (a->kind != b->kind) return 0;
    return 1;
}

/* Compatibilité avec coercitions numériques simples (cf. cours). */
int type_compatible(Type *dest, Type *src) {
    if (!dest || !src || dest->kind == T_ERROR || src->kind == T_ERROR ) return 0;
    if (type_equal(dest, src)) return 1;

    int dest_num = (dest->kind == T_INT || dest->kind == T_DOUBLE);
    int src_num  = (src->kind  == T_INT || src->kind  == T_DOUBLE);

    // int et double compatibles seulement si coercitif = 1
    if (dest_num && src_num) return mode_coercitif;

    return 0;   
}
