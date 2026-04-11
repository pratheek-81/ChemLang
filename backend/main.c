#include <stdio.h>
#include "chem_utils.h"

extern FILE *yyin;
extern int yyparse();

int main(int argc, char **argv) {
    load_elements("data/elements.json"); // Load periodic table

    if(argc > 1) {
        yyin = fopen(argv[1], "r");
        if(!yyin) { perror("fopen"); return 1; }
    } else {
        yyin = stdin;
        printf("Enter ChemLang commands (terminate lines with semicolon ';', Ctrl+D to exit):\n");
    }

    yyparse();
    return 0;
}