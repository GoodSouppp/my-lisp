#ifndef TAB_SYMB_H
#define TAB_SYMB_H

#include "types.h"




typedef struct maillon {
    char *nom;
    Value *v;
    int imperatif; // 0 : rien, 1 = typeconst, 2 = const 
    struct maillon *suivant;
    struct maillon *precedent;
} Maillon;

typedef Maillon *chaine;

extern chaine table_var;

void init_mode_typage(int mode);
Maillon *chercher_maillon(char *id);
elt_Type code_donne_type(int type_donne);
char *dupliquer_nom(char *n);
Value *dupliquer_value(Value v);
Maillon *ajouter_maillon(char *id, Value val, int imperatif);
Value charger_id(char *nom_id);
void liberer_value(Value *v);
Value assigner(int imperatif, int type, char *id, Value val);
void libere_maillon(Maillon *m);
void liberer_val_t(Value v);
void libere_tout(void);
void suppr_id(char *id);
Value creer_liste(Value premier_elt);
Value ajouter_liste(Value liste, Value elt);

#endif