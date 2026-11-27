#ifndef TYPES_H
#define TYPES_H

//Fichier repris et réadapté d'un des premiers TP

typedef struct Value Value;

extern int mode_coercitif; //on la def ailleurs mais tout le monde en a besoin notamment
// pour le type des listes et des vérifications dans type_comptible

typedef enum {
    True = 1,
    False = 0
}boolean;
//implémentation type boolean

/* Types du langage (cf. cours : enum + union). */
typedef enum {
    T_ERROR,   /* type d'erreur (propagation en cascade) */
    T_BOOL,
    T_INT,
    T_DOUBLE,
    T_LIST,
    T_VIDE //Pour ne pas laisser le type de la liste sans rien dedans
} elt_Type; 
//Types repris du TP2 il me semble et réadaptés à la consigne

typedef struct Type {
    elt_Type kind;
    elt_Type TypeListe; //Champ utilisé uniquement si kind == TY_LIST
} Type; 
//Permet de connaître le type de la valeur
//si c'est une liste permet de connaître le type de cette dernière



typedef struct {
    Type elt;
    int len;
    Value *vals;
}List;
//Implémentation de la liste, Je me rends compte trop tard que elt est redondant de TypeListe

struct Value {
    Type type;
    union {
        int i;
        double d;
        boolean b;
        List *l;
    }as;//Permet de ne pas créer un union en dehors qui ne servirait qu'a cette struct
};
//S



const char *type_to_string(Type *t);//def dans votre TP
int         type_equal(Type *a, Type *b); //def dans votre TP
int         type_compatible(Type *dest, Type *src); 
//def dans votre TP mais refaite afin de gérer le mode coercitif et les types du projet

#endif
