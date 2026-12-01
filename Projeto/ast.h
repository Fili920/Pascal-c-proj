#pragma once
// AST definitions
#ifndef __ast_h__
#define __ast_h__

#include "symtab.h"

// AST for expressions
struct _Expr {
  enum { 
    E_INTEGER,
    E_OPERATION,
    E_BOOLEAN,
    E_VARIABLE,
    E_STRING
  } kind;
  union {
    int value; // for integer values
    struct { 
      int operator; // PLUS, MINUS, etc 
      struct _Expr* left;
      struct _Expr* right;
    } op; // for binary expressions
    int boolValue; // for boolean values
    char* varName; // for variable names
    char* strValue; // for string values

  } attr;
};

typedef struct _Expr Expr; // Convenience typedef

struct _Cmd{
  enum {
    C_ASSIGN,
    C_IF,
    C_WHILE,
    C_BLOCK,
    C_WRITE,
    C_READ
  } kind;
  union {
    struct { 
      char* var; 
      Expr* expr; 
    } assign; // for assignment commands
    struct { 
      Expr* cond; 
      struct _Cmd* then_branch; 
      struct _Cmd* else_branch; 
    } if_cmd; // for if commands
    struct { 
      Expr* cond; 
      struct _Cmd* body; 
    } while_cmd; // for while commands
    struct { 
      struct _Cmd** cmds; 
      int count; 
    } block; // for block commands
    struct { 
      struct _Expr** expr; 
      int count; 
    } write_cmd; // for write commands
    struct { 
      char* var; 
    } read_cmd; // for read commands
  } attr;
};

typedef struct _Cmd Cmd;


typedef struct {
   char *name;
    Type type;
   } Decl;
typedef struct {
   Decl *items;
    int count; 
  } DeclList;
extern DeclList decls;

Expr* ast_integer(int v);
Expr* ast_operation(int operator, Expr* left, Expr* right);
Expr* ast_boolean(int v);
Expr* ast_variable(char* name);
Expr* ast_string(char* value);

Cmd* ast_assign(char* var, Expr* expr);
Cmd* ast_if(Expr* cond, Cmd* then_branch, Cmd* else_branch);
Cmd* ast_while(Expr* cond, Cmd* body);
Cmd* ast_block(Cmd** cmds, int count);
Cmd* ast_block_add(Cmd* block, Cmd* cmd);
Cmd* ast_write(Expr** expr, int count);
Cmd* ast_write_add(Cmd* write_cmd, Expr* expr);
Cmd* ast_read(char* var);

void ast_add_waiting_type(char* name);                // Adds a variable declaration with a waiting type to the list of declarations
void ast_add_decl(Type type);                         // Adds a type to the declared variables waiting for a type to be assigned


// Prints the abstract syntax tree rooted at 'root' (see implementation in ast_print.c)
const char* op_name(int op);
void print_ast(Cmd* root);

#endif
