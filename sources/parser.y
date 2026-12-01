%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calculs.h"
#include "tab_symbols.h"    
#include <signal.h>

int yylex(void);
void yyerror(const char *s);

int mode_coercitif = 1;
extern int erreur_lexical;
int quitter = 0;

void gerer_quitter(int sig) {//Comme vu en prog système, pour fermer proprement en cas de Ctrl-C, et est aussi appelé en cas de quit
    fprintf(stdout, "\nAu revoir !\n");
    (void)sig;//evite le warning
    quitter = 1;
}

%}

%code requires { #include "types.h" } //mis ici sinon bugs

%union { int intval; double floatval; char *IDval; Value valeur; }

%token <intval> NUM
%token <floatval> FNUM
%token <IDval> ID
%token INT DOUBLE BOOL LIST CONST TYPECONST TRUE FALSE
%token AND OR NOT
%token FEXP FLOG FCOS FSIN FSQRT FSUM FLEN
%token SYMBOLS DELETE QUIT
%token EG NEG PP PG PPE PGE
%token PLUS MOINS MUL DIV POW
%token LPAREN RPAREN
%token NEWLINE TOK_ERROR

%type <valeur> ligne expr booly test ma_liste liste suite_plus suite_mul suite_and suite_or
%type <intval> type imperatif foncs_val fonction_liste comparaison

%destructor { free($$); } ID
%destructor { liberer_val_t($$); } ligne expr booly test ma_liste liste suite_plus suite_mul suite_and suite_or //permet de reparer les fuites mémoires efficacement

%define parse.error verbose
%define parse.lac full //Oblige le parser à regarder la validité de toute la ligne avant d'en executer une partie valide, empeche une entrée erronée de fonctionner meme si partiellement

%%

prog:
    ligne NEWLINE { afficher_var($1); liberer_val_t($1);}
  | ligne { afficher_var($1); liberer_val_t($1);}
  | QUIT NEWLINE {  gerer_quitter(SIGINT); }
  | QUIT {  gerer_quitter(SIGINT); }
  | SYMBOLS NEWLINE { affichage_var(); }
  | SYMBOLS { affichage_var(); }
  | DELETE ID { suppr_id($2); free($2); }
  | DELETE ID NEWLINE { suppr_id($2); free($2); }
  | error NEWLINE { yyerrok; }
  | TOK_ERROR NEWLINE { yyerrok; }
  | TOK_ERROR { yyerrok; }
  | NEWLINE {}
    ;


ligne:
    type ID EG expr            { $$ = assigner(0, $1, $2, $4); free($2); } //après réflecion, une seule fonction avec des paramètres pour chaque possibilité est mieux que 1 pour chaque possibilité
   | imperatif type ID EG expr { $$ = assigner($1, $2, $3, $5); free($3); }
   | imperatif ID EG expr      { $$ = assigner($1, 0, $2, $4); free($2); }
   | ID EG expr                { $$ = assigner(0, 0, $1, $3); free($1); }
   | expr                      { $$ = $1; }
    ;

imperatif:
    TYPECONST { $$ = 1; }
   | CONST    { $$ = 2; }
   ;

type:
    INT    { $$ = 1; }
   | DOUBLE { $$ = 2; }
   | BOOL   { $$ = 3; }
   | LIST   { $$ = 4; }
   ;

expr : 
    NUM  { $$ = un_int($1); }
   | FNUM { $$ = un_float($1); }
   | booly { $$ = $1; }
   | MOINS NUM   { $$ = un_int(-$2); }
   | MOINS FNUM  { $$ = un_float(-$2); }
   | ID   { $$ = charger_id($1); free($1); }
   | LPAREN MOINS expr expr RPAREN         { $$ = Soustrait($3, $4); }
   | LPAREN PLUS suite_plus RPAREN         { $$ = $3; }
   | LPAREN MUL suite_mul RPAREN           { $$ = $3; }
   | LPAREN DIV expr expr RPAREN           { $$ = Divise($3, $4); } //verifie deja la div par 0 donc pas besoin ici
   | LPAREN POW expr expr RPAREN           { $$ = Pouissance($3, $4); }
   | LPAREN fonction_liste ma_liste RPAREN { $$ = Appliquer_fonct($2, $3); }
   | LPAREN LIST liste RPAREN              { $$ = $3; }
   | LPAREN comparaison expr expr RPAREN   { $$ = Comparer($2, $3, $4); }
   | LPAREN foncs_val expr RPAREN          { $$ = Appliquer_fonct_val($2, $3); }
   ;

suite_plus:
    expr expr       { $$ = Somme($1, $2); }
   | suite_plus expr { $$ = Somme($1, $2); }
   ;

suite_mul:
    expr expr      { $$ = Multi($1, $2); }
   | suite_mul expr { $$ = Multi($1, $2); }
   ;

foncs_val : FEXP  { $$ = 1; }
          | FLOG  { $$ = 2; }
          | FCOS  { $$ = 3; }
          | FSIN  { $$ = 4; }
          | FSQRT { $$ = 5; }
          ;

fonction_liste:
    FSUM { $$ = 1; }
   | FLEN { $$ = 0; }
   ;

ma_liste:
    expr { $$ = $1; }
    ;

comparaison :
    EG  { $$ = 1; }
   | NEG { $$ = 2; }
   | PP  { $$ = 3; }
   | PG  { $$ = 4; }
   | PPE { $$ = 5; }
   | PGE { $$ = 6; }
   ;

liste : 
     expr { $$ = creer_liste($1); }
    | liste expr { $$ = ajouter_liste($1, $2); }
    ;

booly :
    TRUE  { $$ = un_bool(True); }
   | FALSE { $$ = un_bool(False); } 
   | test  { $$ = $1; }
   ;

test :
    LPAREN AND suite_and RPAREN { $$ = $3; }
   | LPAREN OR suite_or RPAREN  { $$ = $3; }
   | LPAREN NOT expr RPAREN { $$ = gerer_not($3); }
   ;

suite_and :
    expr expr      { $$ = gerer_et($1, $2); }
   | suite_and expr { $$ = gerer_et($1, $2); }
   ;

suite_or :
    expr expr     { $$ = gerer_ou($1, $2); }
   | suite_or expr { $$ = gerer_ou($1, $2); }
   ;

%%

extern int yylex_destroy(void); 

void yyerror(const char *s) {
    if ( erreur_lexical ) {
        erreur_lexical = 0;
        return;
    }
    else{
        fprintf(stderr, "[Syntaxique] %s\n", s);
    }
    
}

typedef struct yy_buffer_state *YY_BUFFER_STATE;
extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

int main(int argc, char **argv) {
    if (argc > 1 && atoi(argv[1]) == 0) {
        mode_coercitif = 0;
    }
    init_mode_typage(mode_coercitif);

    struct sigaction sa; //partie pour gérer le Ctrl-C et fermer proprement
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = gerer_quitter;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; 
    sigaction(SIGINT, &sa, NULL);

    char line[1024];
    while (!quitter) {
        fprintf(stdout, "\n");
        printf(">> ");
        fflush(stdout);
        
        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }

        YY_BUFFER_STATE buf = yy_scan_string(line);
        yyparse();
        yy_delete_buffer(buf);
    }
    libere_tout();
    yylex_destroy();
    return 0;
}