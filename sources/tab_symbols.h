#ifndef TAB_SYMB_H
#define TAB_SYMB_H

#include "types.h"




typedef struct maillon {
    char *nom;
    Value *v;
    int imperatif; // 0 : rien, 1 = typeconst, 2 = const 
    struct maillon *suivant;
    struct maillon *precedent;
} Maillon; //Structure de la liste chaînée, contient toutes les infos nécessaires  au bon traitement d'une valeur

typedef Maillon *chaine;

extern chaine table_var;
//L'adresse de la tête de chaîne

void init_mode_typage(int mode);
//change le mode coercitif si spécifié en argument du ./my-lisp
Maillon *chercher_maillon(char *id);
//renvoie l'adresse du maillon au nom recherché, s'il existe
elt_Type code_donne_type(int type_donne);
//Renvoie le type d'une valeur si précisé dans la ligne de commande 
//( int x = 4 envoie 1 à la fonction qui renverra T_INT )
char *dupliquer_nom(char *n);
//Sert à recopier proprement un nom de valeur dans une nouvelle zone mémoire et renvoyer l'adresse de la copie
Value *dupliquer_value(Value v);
//Renvoie l'adresse de la Value donnée afin de la rentrer dans un Maillon
Maillon *ajouter_maillon(char *id, Value val, int imperatif);
//Ajoute un maillon à la fin de la chaîne
Value charger_id(char *nom_id);
//Renvoie la value pour l'id donné, si elle existe
void liberer_value(Value *v);
//Libère la mémoire prise par une Value dans un Maillon
Value assigner(int imperatif, int type, char *id, Value val);
//Sert à assigner une valeur à un id avec des options ( type explicite, restriction ) ( ex : x = 5 assigne 5 à x)
void libere_maillon(Maillon *m);
//Libère la mémoire occupée par un Maillon
void liberer_val_t(Value v);
//Permet de ne pas avoir de fuite mémoire critique et libère la mémoire d'une Value intermédiaire, 
//notamment celle des listes qui peuvent les composer
void libere_tout(void);
//libère la chaine de Maillons
void suppr_id(char *id);
//supprime proprement un id de la liste chaînée s'il existe et libère son espace mémoire
Value creer_liste(Value premier_elt);
//Créé une liste et y ajoute sa première valeur, renvoie la Value associée
Value ajouter_liste(Value liste, Value elt);
//Ajoute une valeur à la fin de la listé donnée, si elle existe

#endif