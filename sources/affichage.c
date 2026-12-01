#include "affichage.h"
#include <stdio.h>
#include <string.h>

void message_erreur_semantique(char *message){
    fprintf(stderr, "[ Erreur Semantique ] : %s", message);
}

int taille_str(char *c){
    int compteur = 0;
    for ( int i = 0 ; c[i]!= '\0' ; i ++ ){
        compteur ++;
    }
    return compteur;
}

int taille_int(int i){
    int compteur = 0;
    while ( i >= 10 ){
        i = i/10;
        compteur ++;
    }
    return compteur;
}
void affichage_var(){
    Maillon *m = table_var;
    int n;
    fprintf(stdout, "\n+-----------------------------------------+\n");
    fprintf(stdout, "| Identifiant | Type    | Valeur          |\n");
    fprintf(stdout, "+-----------------------------------------+");
    while ( m != NULL ){
        fprintf(stdout, "\n| ");
        n = fprintf(stdout, "%.11s", m->nom);  //max 11 sinon decale tout
        for ( int i = 0 ; i < 11-n ; i ++ ){
            fprintf(stdout, " ");
        }
        fprintf(stdout, " | ");
        n = 0; //va servir à compter le nb de caractères écrits afin de savoir le nb d'espaces à mettre
        switch(m->v->type.kind){
//j'aurais pu me servir de la fonction juste en dessous, mais de cette manière je compte facilement ce que ma fonction écrit
            case T_INT:
                fprintf(stdout, "int     | ");
                n = fprintf(stdout, "%d", m->v->as.i);
                break;
            case T_DOUBLE:
                fprintf(stdout, "double  | ");
                n = fprintf(stdout, "%.2f", m->v->as.d);
                break;
            case T_BOOL:
                fprintf(stdout, "bool    | ");
                n = fprintf(stdout, "%s", (m->v->as.b == True) ? "True" : "False");
                break;
            case T_LIST:
                fprintf(stdout, "list    | ");
                n = fprintf(stdout, "[");
                for ( int i = 0 ; i < m->v->as.l->len ; i ++ ){
                    if ( m->v->as.l->vals[i].type.kind == T_INT ){
                        n += fprintf(stdout, "%d", m->v->as.l->vals[i].as.i);
                    }
                    else if ( m->v->as.l->vals[i].type.kind == T_DOUBLE ){
                        n += fprintf(stdout, "%.2f", m->v->as.l->vals[i].as.d);
                    }
                    else if ( m->v->as.l->vals[i].type.kind == T_BOOL ){
                        if ( m->v->as.l->vals[i].as.b == True ) n += fprintf(stdout, "True");
                        else n += fprintf(stdout, "False");
                    }
                    else {}
                    if ( i != m->v->as.l->len-1 ) n += fprintf(stdout, ", ");
                }
                n += fprintf(stdout, "]");
                break;
            default:
                break;
        }
        for ( int i = 0 ; i < 16-n ; i ++ ){
            fprintf(stdout, " ");
        }
        fprintf(stdout, "|");
        m = m->suivant;
    }
    fprintf(stdout, "\n+-----------------------------------------+\n");
}

void afficher_var(Value v){
        if ( v.type.kind == T_INT ){
            fprintf(stdout, "%d", v.as.i);
        }
        else if ( v.type.kind == T_DOUBLE ){
            fprintf(stdout, "%.2f", v.as.d);
        }
        else if ( v.type.kind == T_LIST ){
            fprintf(stdout, "[");
            for ( int i = 0 ; i < v.as.l->len ; i++ ){
                afficher_var(v.as.l->vals[i]);
                if ( i != v.as.l->len - 1) fprintf(stdout, ", ");
            }
            fprintf(stdout, "]");
        }
        else if ( v.type.kind == T_BOOL )fprintf(stdout, "%s", (v.as.b == True) ? "True " : "False");
        else {}
}

void erreur_coer(){
    message_erreur_semantique("Int et Double incompatibles sans coertivité");
}