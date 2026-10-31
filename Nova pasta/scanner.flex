%{
// HEADERS
#include <stdlib.h>
#include "parser.h"

// variables maintained by the lexical analyser
int yyline = 1;
%}

%option noyywrap

%%
[ \t]+ {  }
#.*\n { yyline++; }
\n { yyline++; }

\-?[0-9]+ { 
   yylval.intValue = atoi(yytext);
   return INT; 
}
"+" { return PLUS; }
"-" { return MINUS;}
"*" { return MULT;}
"/" { return DIV;} //divisão
"%" { return DIVR;} //resto da divisão
"="  {return EQUAL;}
"<>" {return NEQUAL;} // true quando diferentes
">"  {return GREATER;}
"<"  {return MINOR;}
">=" {return GREATERN;}
"<=" {return MINORN;}
.  { yyerror("unexpected character"); }
%%

