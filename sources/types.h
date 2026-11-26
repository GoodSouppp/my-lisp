#ifndef TYPES_H
#define TYPES_H

typedef struct Value Value;

extern int mode_coercitif;

typedef enum {
    True = 1,
    False = 0
}boolean;

/* Types du langage (cf. cours : enum + union). */
typedef enum {
    T_ERROR,   /* type d'erreur (propagation sans cascade) */
    T_BOOL,
    T_INT,
    T_DOUBLE,
    T_LIST,
    T_VIDE //Pour ne pas laisser le type de la liste sans rien dedans
} elt_Type;

typedef struct Type {
    elt_Type kind;
    /* Champ utilisé uniquement si kind == TY_LIST */
    elt_Type TypeListe;
} Type;


typedef struct {
    Type elt;
    int len;
    Value *vals;
}List;


struct Value {
    Type type;
    union {
        int i;
        double d;
        boolean b;
        List *l;
    }as;
};

/* Singletons pour les types primitifs (pas d'allocation dynamique). */
extern Type *type_void, *type_bool, *type_int, *type_double, *type_char, *type_error;

extern int mode_liste; //on la def ailleurs mais tout le monde en a besoin pour le type des listes

void        types_init(void);
Type       *type_func(Type *ret, Type **params, int nparams);
const char *type_to_string(Type *t);
int         type_equal(Type *a, Type *b);
int         type_compatible(Type *dest, Type *src);

#endif
