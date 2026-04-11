%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
%}

%%

"BALANCE"       { return BALANCE; }
"MASS"          { return MASS; }
"FIND"          { return FIND; }
"element"       { return ELEMENT; }
"WHERE"         { return WHERE; }
"->"            { return ARROW; }
"+"             { return PLUS; }
";"             { return SEMICOLON; }

[A-Za-z0-9\(\)\[\]]+   { yylval.str = strdup(yytext); return ID_TOKEN; }

[ \t\n]+        { /* skip whitespace */ }
.               { return yytext[0]; }

%%

int yywrap(void) { return 1; }