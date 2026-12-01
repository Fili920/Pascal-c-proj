%{
// HEADERS
#include <stdlib.h>
#include "parser.h"
#include <string.h>
#include <ctype.h>

// variables maintained by the lexical analyser
int yyline = 1;
%}

%option noyywrap
%option caseless
%x COMMENT_BRACE
%x COMMENT_PAREN

%%
[ \t\r]+ {  }
\n { yyline++; }


"{"                      { BEGIN(COMMENT_BRACE); }
<COMMENT_BRACE>"}"       { BEGIN(INITIAL); }
<COMMENT_BRACE>\n        { yyline++; }
<COMMENT_BRACE>[^}\n]+   { }
<COMMENT_BRACE><<EOF>>   { yyerror("unterminated comment"); return 0; }

"(*"                     { BEGIN(COMMENT_PAREN); }
<COMMENT_PAREN>"*)"      { BEGIN(INITIAL); }
<COMMENT_PAREN>\n        { yyline++; }
<COMMENT_PAREN>[^*\n]+   { }
<COMMENT_PAREN>"*"       { }
<COMMENT_PAREN><<EOF>>   { yyerror("unterminated comment"); return 0; }


"and" { return AND;}
"or" { return OR;}
"not" { return NOT;}

"if" {return IF;}
"then" {return THEN;}
"else" {return ELSE;}
"while" {return WHILE;}
"do" {return DO;}

"begin" {return BEGINPROG;}
"end" {return ENDPROG;}

"read" {return READ;}
"write" {return WRITE;}

"div" { return DIV;} 
"mod" { return MOD;}

"true" { yylval.intValue = 1; return BOOL;}
"false" { yylval.intValue = 0; return BOOL;}

"var"     { return VAR; }
"integer" { return TYINT; }
"boolean" { return TYBOOL; }

[0-9]+ { 
   yylval.intValue = atoi(yytext);
   return INT; 
}

[a-zA-Z][_a-zA-Z0-9]* {
   yylval.stringValue = strdup(yytext);
   for (char *p = yylval.stringValue; *p; p++)
      *p = tolower((unsigned char) *p);
   return ID; 
}


'[^'\n]*' {yylval.stringValue = strndup(yytext + 1, yyleng - 2);return STRINGS;}


"(" {return LPAREN;}
")" {return RPAREN;}
"," {return COMMA;}
";" {return SEMICOLON;}
"." {return DOT;}
":" {return COLON;}
"/" {return DIVIDE;}
":=" {return ATRI;}
"+" { return PLUS; }
"-" { return MINUS;}
"*" { return MULT;}
"=" {return EQUAL;}
"<>" {return NEQUAL;} 
">" {return GREATER;}
"<" {return MINOR;}
">=" {return GREATERN;}
"<=" {return MINORN;}

.  { yyerror("unexpected character"); }
%%

