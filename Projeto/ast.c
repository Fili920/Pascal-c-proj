// AST constructor functions
 
#include <stdio.h>  // for printf, snprintf, fopen
#include <stdlib.h> // for malloc
#include "ast.h" // AST header
#include "parser.h" // for operator tokens (PLUS, ...), yyparse, yyin, yyerror
 
Expr* root = 0;

Expr* ast_integer(int v) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_INTEGER;
  node->attr.value = v;
  return node;
}

Expr* ast_operation
(int operator, Expr* left, Expr* right) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_OPERATION;
  node->attr.op.operator = operator;
  node->attr.op.left = left;
  node->attr.op.right = right;
  return node;
}

/* ---------- AST printing ---------- */
 
/* Name of an operator, for printing.
   TODO: add the remaining operators (MINUS, MULT, DIV, AND, OR, ...)
   with the names used in your parser.bison */
static const char* op_name(int op) {
  switch (op) {
    case PLUS: return "+";
    default:   return "?";
  }
}
 
/* Prints the label of a single node (no children, no newline). */
static void print_label(Expr* e) {
  if (e == 0) {
    printf("(null)");
  } else if (e->kind == E_INTEGER) {
    printf("INT %d", e->attr.value);
  } else if (e->kind == E_OPERATION) {
    printf("OP %s", op_name(e->attr.op.operator));
  } else {
    printf("(unknown node)");
  }
}
 
/* Recursive helper.
   prefix  - indentation accumulated from the ancestors
   is_last - 1 if this node is the last child of its parent */
static void print_ast_rec(Expr* e, const char* prefix, int is_last) {
  char child_prefix[256];
 
  printf("%s%s", prefix, is_last ? "`-- " : "|-- ");
  print_label(e);
  printf("\n");
 
  if (e != 0 && e->kind == E_OPERATION) {
    snprintf(child_prefix, sizeof(child_prefix), "%s%s",
             prefix, is_last ? "    " : "|   ");
    print_ast_rec(e->attr.op.left,  child_prefix, 0);
    print_ast_rec(e->attr.op.right, child_prefix, 1);
  }
}
 
/* Prints the abstract syntax tree rooted at 'root'. */
void print_ast(Expr* root) {
  print_label(root);
  printf("\n");
 
  if (root != 0 && root->kind == E_OPERATION) {
    print_ast_rec(root->attr.op.left,  "", 0);
    print_ast_rec(root->attr.op.right, "", 1);
  }
}
 
/* ---------- Evaluation ---------- */
 
int eval(Expr* expr) {
  int result = 0;
  if (expr == 0) {
    yyerror("Null expression!!");
  }
  else if (expr->kind == E_INTEGER) {
    result = expr->attr.value;
  }
  else if (expr->kind == E_OPERATION) {
    int vLeft = eval(expr->attr.op.left);
    int vRight = eval(expr->attr.op.right);
    switch (expr->attr.op.operator) {
      case PLUS:
        result = vLeft + vRight;
        break;
      // TODO Other cases here ...
      default: yyerror("Unknown operator!");
    }
  }
  return result;
}
 
/* ---------- Main ---------- */
 
int main(int argc, char** argv) {
  --argc; ++argv;
  if (argc != 0) {
    yyin = fopen(*argv, "r");
    if (!yyin) {
      printf("'%s': could not open file\n", *argv);
      return 1;
    }
  } //  yyin = stdin
  if (yyparse() == 0) {
      printf("AST:\n");
      print_ast(root);
      printf("Result = %d\n", eval(root));
  }
  return 0;
}