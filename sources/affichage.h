#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include"tab_symbols.h"
#include"types.h"

extern chaine table_var;
 

void message_erreur_semantique(char * message);

int taille_str(char *c);

int taille_int(int i);

void affichage_var();

void afficher_var(Value v);

void erreur_coer();

#endif