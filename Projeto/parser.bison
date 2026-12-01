// Tokens
%token 
  INT  
  PLUS
  MINUS
  MULT
  DIVIDE
  DIV
  MOD
  LPAREN
  RPAREN
  COMMA
  SEMICOLON
  COLON
  DOT
  EQUAL
  NEQUAL
  GREATER
  MINOR
  GREATERN
  MINORN
  AND
  OR
  NOT
  STRINGS
  ID
  READ
  WRITE
  ENDPROG
  BEGINPROG
  IF
  THEN
  ELSE
  WHILE
  DO
  ATRI
  BOOL
  VAR
  TYINT
  TYBOOL

// Operator associativity & precedence 

%left OR
%left AND
%right NOT
%nonassoc EQUAL NEQUAL GREATER MINOR GREATERN MINORN
%left PLUS MINUS
%left MULT DIVIDE DIV MOD
%right UMINUS


%nonassoc THEN
%nonassoc ELSE

// Root-level grammar symbol
%start program;

// Types/values in association to grammar symbols.
%union {
  int intValue;
  char* stringValue;
  Expr* exprValue; 
  Cmd* cmdValue;
}

%type <intValue> INT

%type <stringValue> STRINGS
%type <intValue> BOOL
%type <stringValue> ID
%type <exprValue> expr
%type <cmdValue> cmd
%type <cmdValue> block
%type <cmdValue> cmd_list
%type <cmdValue> write_args
%type <exprValue> arg
%type <intValue> type

// Use "%code requires" to make declarations go
// into both parser.c and parser.h
%code requires {
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

extern int yylex();
extern int yyline;
extern char* yytext;
extern FILE* yyin;
extern void yyerror(const char* msg);
extern Cmd* root;
}

%%
program: var_decl block DOT { root = $1;}

var_decl: /*Empty*/ | VAR decl_list;

decl_list: decl | decl_list decl;

decl: id_list COLON type SEMICOLON {ast_add_decl($3);};
id_list: 
  id  {ast_add_waiting_type($1);};
  | id_list COMMA id {ast_add_waiting_type($3);};

type: TYINT {$$ = TY_INT; } | TYBOOL { $$ = TY_BOOL; } ;

block: 
  BEGINPROG cmd_list SEMICOLON ENDPROG{
    $$ = $2;
  }
  |
  BEGINPROG cmd_list ENDPROG{
    $$ = $2;
  }
  |
  BEGINPROG ENDPROG{
    $$ = ast_block(NULL,0);
  }

cmd_list:
  cmd {
    $$ = ast_block_add(ast_block(NULL,0),$1);
  }
  |
  cmd_list SEMICOLON cmd {
    $$ = ast_block_add($1,$3);
  }



cmd:
  ID ATRI expr {
    $$ = ast_assign($1,$3);
  }
  |
  IF expr THEN cmd{
    $$ = ast_if($2,$4,NULL);
  }
  |
  IF expr THEN cmd ELSE cmd{
    $$ = ast_if($2,$4,$6);
  }
  |
  WHILE expr DO cmd{
    $$ = ast_while($2,$4);
  }
  |
  READ LPAREN ID RPAREN{
    $$ = ast_read($3);
  }
  |
  WRITE LPAREN write_args RPAREN{
    $$ = $3;
  }
  |
  block{
    $$ = $1;
  }

write_args: 
  arg{
    $$ = ast_write_add(ast_write(NULL, 0), $1);
  }
  |
  write_args COMMA arg{
    $$ = ast_write_add($1, $3);
  }


arg: 
  expr{
    $$ = $1;
  }
  |
  STRINGS {
    $$ = ast_string($1);
  }

expr: 
  INT { 
    $$ = ast_integer($1); 
  }
  | 
  expr PLUS expr { 
    $$ = ast_operation(PLUS, $1, $3); 
  } 
  |
  expr MINUS expr { 
    $$ = ast_operation(MINUS, $1, $3); 
  }
  |
  expr DIVIDE expr { 
    $$ = ast_operation(DIVIDE, $1, $3); 
  }
  |
  expr MULT expr { 
    $$ = ast_operation(MULT, $1, $3); 
  }
  |
  expr DIV expr { 
    $$ = ast_operation(DIV, $1, $3); 
  }
  |
  expr MOD expr { 
    $$ = ast_operation(MOD, $1, $3); 
  }
  |
  expr EQUAL expr { 
    $$ = ast_operation(EQUAL, $1, $3); 
  }
  |
  expr NEQUAL expr { 
    $$ = ast_operation(NEQUAL, $1, $3); 
  }
  |
  expr GREATER expr { 
    $$ = ast_operation(GREATER, $1, $3); 
  }
  |
  expr MINOR expr { 
    $$ = ast_operation(MINOR, $1, $3); 
  }
  |
  expr GREATERN expr { 
    $$ = ast_operation(GREATERN, $1, $3); 
  }
  |
  expr MINORN expr { 
    $$ = ast_operation(MINORN, $1, $3); 
  }
  |
  expr AND expr { 
    $$ = ast_operation(AND, $1, $3); 
  }
  |
  expr OR expr { 
    $$ = ast_operation(OR, $1, $3); 
  }
  |
  NOT expr { 
    $$ = ast_operation(NOT,$2,NULL); 
  }
  |
  ID {$$ = ast_variable($1);}
  |
  LPAREN expr RPAREN{
    $$ = $2;
  }
  |
  MINUS expr %prec UMINUS{
    $$ = ast_operation(MINUS,$2,NULL);
  } 
  |
  BOOL {
    $$ = ast_boolean($1);
  }
  ;
%%

void yyerror(const char* err) {
  printf("Line %d: %s - '%s'\n", yyline, err, yytext  );
}

