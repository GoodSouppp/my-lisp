#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include"tab_symbols.h"
#include"types.h"

extern chaine table_var;
//sert à affichage_var pour avoir accès à la liste chaînée
 

void message_erreur_semantique(char * message); 
//Affiche le message d'erreur semantique accompagné du message passé en paramètre

int taille_str(char *c);
//renvoie la taille d'une chaine de caractères, servait dans une ancienne version de mon affichage global

int taille_int(int i);
//renvoie la taille d'un int, servait aussi dans une ancienne version de mon affichage global

void affichage_var();
//affichage global de toutes les variables, celles dépassant la taille de la case qui leur 
//est donnée pour s'afficher finissent par '...'

void afficher_var(Value v);
//Affichage d'une valeur de tout type valide

void erreur_coer();
//Message d'erreur si le mode coercitif n'est pas respecté

#endif