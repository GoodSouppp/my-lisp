#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tab_symbols.h"
#include "affichage.h"

chaine table_var = NULL;

void init_mode_typage(int mode){
    mode_coercitif = mode;
}

Maillon *chercher_maillon(char *id) {
    Maillon *courant = table_var;
    while (courant != NULL) {//simple parcours de liste chainée
        if (strcmp(courant->nom, id) == 0) {
            return courant;
        }
        if ( courant->suivant != NULL )courant = courant->suivant;
        else courant = NULL;
    }
    return NULL;
}

elt_Type code_donne_type(int type_donne) {
    switch (type_donne) {
        case 1: return T_INT;
        case 2: return T_DOUBLE;
        case 3: return T_BOOL;
        case 4: return T_LIST;
        default: return T_ERROR;
    }
}

char *dupliquer_nom(char* n){
    if ( n == NULL ) return NULL;
    char *nouv;
    int taille = 0;
    int i;
    while ( n[taille] != '\0' ){
        taille ++;
    }
    if ( (nouv = (malloc(sizeof(char)*(taille+1)))) == NULL ){
        fprintf(stderr, "Erreur allocation mémoire\n");
        return NULL;
    }
    for ( i = 0 ; i < taille ; i ++ ){//copie propre par caractère
        nouv[i] = n[i];
    }
    nouv[i] = '\0';
    return nouv;
}

Value *dupliquer_value(Value v) {
    Value *nouveau = malloc(sizeof(Value));
    if (nouveau == NULL) {
        free(nouveau);
        return NULL;
    }
    nouveau->type = v.type;

    switch (v.type.kind) {
        case T_INT:
            nouveau->as.i = v.as.i;
            break;

        case T_DOUBLE:
            nouveau->as.d = v.as.d;break;

        case T_BOOL:
            nouveau->as.b = v.as.b;break;

        case T_LIST:
            if (v.as.l == NULL) {
                nouveau->as.l = NULL;
            } else {
                nouveau->as.l = malloc(sizeof(List));
                if (nouveau->as.l == NULL) {
                    free(nouveau);
                    return NULL;
                }
                nouveau->as.l->elt = v.as.l->elt; // on recopie les valeurs recopiables du tipe List
                nouveau->as.l->len = v.as.l->len;

                if (v.as.l->len > 0 && v.as.l->vals != NULL) {
                    nouveau->as.l->vals = malloc(sizeof(Value) * v.as.l->len);
                    if (nouveau->as.l->vals == NULL) { //si la liste à recopier est pas def on annule tout
                        free(nouveau->as.l);
                        free(nouveau);
                        return NULL;
                    }
                    for (int i = 0; i < v.as.l->len; i++) {
                        nouveau->as.l->vals[i] = v.as.l->vals[i];
                    }
                } else {
                    nouveau->as.l->vals = NULL;
                }
            }
            break;

        case T_ERROR:
            break;
        case T_VIDE:
            break;
        default:
            break;
    }

    return nouveau;
}

Maillon *ajouter_maillon(char *id, Value val, int imperatif) {
    Maillon *nouveau = malloc(sizeof(Maillon));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire (Maillon)\n");
        exit(EXIT_FAILURE);
    }
    //creation
    nouveau->nom = dupliquer_nom(id);
    nouveau->v = dupliquer_value(val);
    nouveau->imperatif = imperatif;
    if (nouveau->nom == NULL || nouveau->v == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire (variable)\n");
        exit(EXIT_FAILURE);
    }
    chaine m = table_var;
    if ( m == NULL ) table_var = nouveau, nouveau->precedent = NULL, nouveau->suivant = NULL;
    
    else{
        while ( m->suivant != NULL ) m = m->suivant;   //recherche emplacement
        m->suivant = nouveau;   //insertion
        nouveau->suivant = NULL;
        nouveau->precedent = m;
    }
    return nouveau;

}

Value charger_id(char *nom_id){
    Value res;
    res.type.TypeListe = T_VIDE;
    Maillon *m = chercher_maillon(nom_id);
    if (m == NULL) {
        message_erreur_semantique("La variable donnée n'existe pas");  
        res.type.kind = T_ERROR;
        return res;
    }
    res.type.kind = m->v->type.kind;

    switch (m->v->type.kind) { //remplie la "case" adaptée de la value
        case T_INT:
            res.as.i = m->v->as.i;
            break;
        case T_DOUBLE:
            res.as.d = m->v->as.d;
            break;
        case T_BOOL:
            res.as.b = m->v->as.b;
            break;
        case T_LIST:
            res.type.TypeListe = m->v->type.TypeListe;
            if (m->v->as.l == NULL) {
                res.as.l = NULL;
            } else {
                res.as.l = malloc(sizeof(List));
                if (res.as.l == NULL) {
                    res.type.kind = T_ERROR;
                    return res;
                }
                res.as.l->elt = m->v->as.l->elt;
                res.as.l->len = m->v->as.l->len;
                if (m->v->as.l->len > 0 && m->v->as.l->vals != NULL) {
                    res.as.l->vals = malloc(sizeof(Value) * m->v->as.l->len);
                    if (res.as.l->vals == NULL) {
                        free(res.as.l);
                        res.type.kind = T_ERROR;
                        return res;
                    }
                    for (int i = 0; i < m->v->as.l->len; i++) {
                        res.as.l->vals[i] = m->v->as.l->vals[i];
                    }
                } else {
                    res.as.l->vals = NULL;
                }
            }
            break;
        case T_ERROR:break;
        case T_VIDE: break;
        default:
            break;
    }
    return res;
}

void liberer_value(Value *v) {
    if (v == NULL) return;
    if (v->type.kind == T_LIST && v->as.l != NULL) {
        free(v->as.l->vals);//libère les adresses de valeurs
        free(v->as.l);//libère la liste
    }
    free(v);//libère le reste
}

Value assigner(int imperatif, int type, char *id, Value val) {
    if (val.type.kind == T_ERROR) {
        return val;
    }
    if (type != 0) { //type forcé ?
        elt_Type attendu = T_ERROR;
        if (type == 1) attendu = T_INT;
        else if (type == 2) attendu = T_DOUBLE;
        else if (type == 3) attendu = T_BOOL;
        else if (type == 4) attendu = T_LIST;

        if (val.type.kind != attendu) { //valeur de type différent de celui annoncé ?
            if (attendu == T_DOUBLE && val.type.kind == T_INT && mode_coercitif == 1) {
                val.type.kind = T_DOUBLE;
                val.type.TypeListe = T_VIDE;
                val.as.d = (double)val.as.i;
            } 
            else if (attendu == T_INT && val.type.kind == T_DOUBLE && mode_coercitif == 1) {
                val.type.kind = T_INT;
                val.type.TypeListe = T_VIDE;
                val.as.i = (int)val.as.d;
            }
            else {
                erreur_coer();
                liberer_val_t(val);
                val.type.kind = T_ERROR;
                return val;
            }
        }
    }
    Maillon *m = chercher_maillon(id);
    
    if (m == NULL) {
        m = ajouter_maillon(id, val, imperatif);
    } 
    else {
        if (m->imperatif == 2) {  //Variable Const donc valeur pas modifiable
            message_erreur_semantique("La variable ne peut pas être modifiée");
            liberer_val_t(val);
            val.type.kind = T_ERROR;
        } else if (m->imperatif == 1) {
            if (type_equal(&m->v->type, &val.type) == 1) {
                liberer_value(m->v);
                m->v = dupliquer_value(val);
            } else { //Typeconst donc pareil avec le type
                message_erreur_semantique("Le type d'une variable Typeconst ne peut changer");
                liberer_val_t(val);
                val.type.kind = T_ERROR;
            }
        } else { //sinon on remplace
            liberer_value(m->v);
            m->v = dupliquer_value(val);
            if (imperatif != 0) {
                m->imperatif = imperatif;
            }
        }
    }

    return val;
}

void libere_maillon(Maillon *m) {
    if (m == NULL) return;

    //on l'enleve de la liste
    if (m == table_var) {
        table_var = m->suivant;
        if ( table_var != NULL ){
            table_var->precedent = NULL;
        }
    } 
    else {
        if (m->precedent != NULL) {
            m->precedent->suivant = m->suivant;
        }
        if (m->suivant != NULL) {
            m->suivant->precedent = m->precedent;
        }
    }
    m->precedent = NULL;
    m->suivant = NULL;

    free(m->nom);
    liberer_value(m->v);
    free(m);
}

void liberer_val_t(Value v) { //Evite les fuites memoires avec ces valeurs temporaires ( faisaient crash mon processus)
    if (v.type.kind == T_LIST && v.as.l != NULL) {
        free(v.as.l->vals);
        free(v.as.l);
    }
}

void libere_tout(void) {
    while (table_var != NULL)
        libere_maillon(table_var);//dans libere_maillon table_var deviendra son suivant tant qu'il en existe
}

void suppr_id(char *id) {
    Maillon *m = chercher_maillon(id);
    if (m == NULL) {//pas de nom donné
        message_erreur_semantique("La variable que vous voulez supprimer n'existe pas");
    } else {
        libere_maillon(m);
        printf("Entrée '%s' supprimée.\n", id);
    }
}

Value creer_liste(Value premier_elt) {
    Value res;
    res.type.kind = T_ERROR;
    res.type.TypeListe = T_ERROR;
    //vérifications
    if (premier_elt.type.kind == T_ERROR) {
        return res;
    }
    if (premier_elt.type.kind == T_LIST) {
        message_erreur_semantique("Erreur : liste de listes non supportée");
        liberer_val_t(premier_elt);
        return res;
    }
    Value *vals = malloc(sizeof(Value));
    if (vals == NULL) {
        fprintf(stderr, "Erreur allocation memoire\n");
        return res;
    }
    List *l = malloc(sizeof(List));
    if (l == NULL) {
        free(vals);
        fprintf(stderr, "Erreur allocation memoire\n");
        return res;
    }
    //assignations
    vals[0] = premier_elt;
    l->elt = premier_elt.type;
    l->len = 1;
    l->vals = vals;
    res.type.kind = T_LIST;
    res.type.TypeListe = premier_elt.type.kind;
    res.as.l = l;
    return res;
}

Value ajouter_liste(Value liste, Value elt) {
    Value err;
    err.type.kind = T_ERROR;
    err.type.TypeListe = T_ERROR;
    //verifications
    if (liste.type.kind == T_ERROR || elt.type.kind == T_ERROR) {
        liberer_val_t(liste);
        liberer_val_t(elt);
        return err;
    }

    if (liste.type.kind != T_LIST || liste.as.l == NULL) {
        message_erreur_semantique("ajout dans une valeur qui n'est pas une liste");
        liberer_val_t(liste);
        liberer_val_t(elt);
        return err;
    }

    if (elt.type.kind == T_LIST) {
        message_erreur_semantique("type incompatible lors de l'ajout à la liste");
        liberer_val_t(liste);
        liberer_val_t(elt);
        return err;
    }

    if (type_equal(&liste.as.l->elt, &elt.type) != 1) {
        if (mode_coercitif == 1 && liste.as.l->elt.kind == T_INT && elt.type.kind == T_DOUBLE) {
            for (int i = 0; i < liste.as.l->len; i++) {
                liste.as.l->vals[i].type.kind = T_DOUBLE;
                liste.as.l->vals[i].as.d = un_float((double)liste.as.l->vals[i].as.i);
            }
            liste.as.l->elt.kind = T_DOUBLE;
            liste.type.TypeListe = T_DOUBLE;
        }
        else if (type_compatible(&liste.as.l->elt, &elt.type) == 0) {
            message_erreur_semantique("Erreur : type incompatible lors de l'ajout à la liste");
            liberer_val_t(liste);
            liberer_val_t(elt);
            return err;
        }
    }
    //on aggrandit la liste et on ajoute la valeur
    Value *nouv_vals = realloc(liste.as.l->vals, sizeof(Value) * (liste.as.l->len + 1));
    if (nouv_vals == NULL) {
        fprintf(stderr, "Erreur allocation mémoire (ajouter_liste)\n");
        liberer_val_t(liste);
        liberer_val_t(elt);
        return err;
    }

    liste.as.l->vals = nouv_vals;
    liste.as.l->vals[liste.as.l->len] = elt;
    liste.as.l->len++;

    return liste;
}

