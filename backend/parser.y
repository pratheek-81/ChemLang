%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chem_utils.h"

extern int yylex();
extern int yyparse();
extern FILE* yyin;
extern int yylineno;

void yyerror(const char *s);
void trim_inplace(char *s);
%}

%union {
    char* str;
}

%token <str> BALANCE MASS FIND ELEMENT WHERE ID_TOKEN
%token <str> ARROW PLUS SEMICOLON

%type <str> formula formula_list

%%

commands:
    | commands command
    ;

command:
      MASS formula SEMICOLON
        {
            printf("IR: { \"cmd\": \"MASS\", \"formula\": \"%s\", \"line\": %d }\n", $2, yylineno);
            if (!validate_formula($2)) {
                fprintf(stderr, "Semantic Error (line %d): Unknown element in formula '%s'\n", yylineno, $2);
            } else {
                compute_mass($2);
            }
            free($2);
        }
    | BALANCE formula_list ARROW formula_list SEMICOLON
        {
            printf("IR: { \"cmd\": \"BALANCE\", \"reactants\": \"%s\", \"products\": \"%s\", \"line\": %d }\n", $2, $4, yylineno);

            if (!$2 || strlen($2) == 0 || !$4 || strlen($4) == 0) {
                fprintf(stderr, "Semantic Error (line %d): Missing reactants or products in BALANCE\n", yylineno);
            } else {
                int ok = 1;
                char *copy = strdup($2);
                char *tok = strtok(copy, "+");
                while (tok) {
                    trim_inplace(tok);
                    if (!validate_formula(tok)) { ok = 0; fprintf(stderr, "Semantic Error (line %d): Unknown element in reactant '%s'\n", yylineno, tok); }
                    tok = strtok(NULL, "+");
                }
                free(copy);
                copy = strdup($4);
                tok = strtok(copy, "+");
                while (tok) {
                    trim_inplace(tok);
                    if (!validate_formula(tok)) { ok = 0; fprintf(stderr, "Semantic Error (line %d): Unknown element in product '%s'\n", yylineno, tok); }
                    tok = strtok(NULL, "+");
                }
                free(copy);

                if (ok) balance_equation($2, $4);
            }

            free($2); free($4);
        }
    | FIND ELEMENT WHERE ID_TOKEN SEMICOLON
        {
            printf("IR: { \"cmd\": \"FIND\", \"subject\": \"element\", \"query\": \"%s\", \"line\": %d }\n", $4, yylineno);
            find_element($4);
            free($4);
        }
    ;


formula_list:
      formula                      { $$ = strdup($1); free($1); }
    | formula_list PLUS formula    
        {
          char *tmp = malloc(strlen($1)+strlen($3)+2);
          sprintf(tmp, "%s+%s", $1, $3);
          $$ = tmp;
          free($1); free($3);
        }
    ;

formula:
      ID_TOKEN    { $$ = strdup($1); free($1); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Syntax Error (line %d): %s\n", yylineno, s);
}