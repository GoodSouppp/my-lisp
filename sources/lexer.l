%{
//Ce fichier a poour base un lexer donné en TP
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "types.h"
#include "parser.tab.h"
#include <limits.h>

/* Erreur lexicale au format de l'annexe A.7 (à déplacer dans error.h) */
static void lex_error(const char *fmt, ...);
%}

%option noyywrap nounput noinput yylineno

DIGIT [0-9]
ID    [a-zA-Z_][a-zA-Z0-9_]*
EXPO  [eE][+-]?{DIGIT}+

%%

[ \t\r]+                     ;                       /* espaces */
"#"[^\n]*                    ;                       /* commentaire # */
"//"[^\n]*                   ;                       /* commentaire // */
\n { return NEWLINE; }     /* fin d'instruction du REPL */

// types
"int" { return INT; }
"double" { return DOUBLE; }
"bool" { return BOOL; }
"list" { return LIST; }
"const" { return CONST; }
"typeconst" { return TYPECONST; }
"true"|"True" { return TRUE; } 
"false"|"False" { return FALSE; }

 //OP logiques
"and" { return AND; }
"or" { return OR; }
"not" { return NOT; }

 // fonctions
"exp" { return FEXP; }
"log" { return FLOG; }
"cos" { return FCOS; }
"sin" { return FSIN; }
"sqrt" { return FSQRT; }
"sum" { return FSUM; }
"len" { return FLEN; }

 //commandes pour l'intéractivité 
"symbols" { return SYMBOLS; }
"delete" { return DELETE; }
"quit" { return QUIT; }

// nombres
{DIGIT}+"."{DIGIT}*({EXPO})? |
{DIGIT}*"."{DIGIT}+({EXPO})? |
{DIGIT}+{EXPO} { yylval.floatval = strtod(yytext, NULL); return FNUM; }

{DIGIT}+ {
           errno = 0;
           long v = strtol(yytext, NULL, 10);
           if (errno == ERANGE || v > INT_MAX) {
              lex_error("Entier trop grand '%s'", yytext);
              return TOK_ERROR;
           }
           yylval.intval = (int)v;
           return NUM;
          }

{DIGIT}+{ID} { lex_error("Identifiant invalide '%s' (ne peut pas commencer par un chiffre)", yytext);
                               return TOK_ERROR; }

 // ID, (après les fonctions pour ne pas prendre les fonctions pour des ID)
{ID} { yylval.IDval = strdup(yytext); return ID; }  /* à free() côté parser */
{ID}[@$%&?~] { lex_error("Caractère inattendu '%c' dans un nom de variable", yytext[yyleng-1]);
                return TOK_ERROR;
              }

 //opérateurs
"=" { return EG; }
"!=" { return NEG; }
"<=" { return PPE; }
">=" { return PGE; }
"<" { return PP; }
">" { return PG; }
"+" { return PLUS; }
"-" { return MOINS; }
"*" { return MUL; }
"/" { return DIV; }
"^" { return POW; }
"(" { return LPAREN; }
")" { return RPAREN; }

//cas inconnu
. { lex_error("Caractère n'appartenant pas au champ lexicale du langage trouvé : '%c'", yytext[0]);
    return TOK_ERROR;
  }

%%

#include <stdarg.h>
static void lex_error(const char *fmt, ...) {
    va_list ap;
    fprintf(stderr, "[Lexicale] (ligne %d) ", yylineno);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}
