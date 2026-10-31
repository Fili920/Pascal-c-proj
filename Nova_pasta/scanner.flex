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

\n { yyline++; }

\-?[0-9]+ { 
   yylval.intValue = atoi(yytext);
   return INT; 
}
// operações logicas 

"and then"  { return AND_THEN;}
"or else"   { return OR_ELSE;}
"and"       { return AND;}
"or"        { return OR;}
"not"       { return NOT;}

//operacoes aritemeticas 
":="{retrun ATRI;}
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

// exprecões condicionais 

"if" {return IF;}
"then"{return THEN;}
"while"{return WHILE;}

// comeco e fim 

"begin"{return BEGIN;}
"end"{retrun END;}

// ler e escrever 

"read"{return READ;}
"write"{return WRITE;}
"EOF"{return END_OF_FILE;}

// strings
strings  a[a-z]*
%%
strings  {sscanf(yytext, "%s", &yyltext.ival);return STRINGS;}

// partesis e virgulas 
"(" {return LPAREN;}
")" {retrun RPAREN;}
"{" {return LBRACE;}
"}" {return RBRACE;}
"," {return COMMA;}
";" {return SEMICOLON;}

//coments
\{[^}]*\}|\(\*.*?\*\)|//[^\r\n]* { yyline++; }
.  { yyerror("unexpected character"); }
%%

