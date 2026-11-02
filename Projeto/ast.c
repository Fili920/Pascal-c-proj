// AST constructor functions
 
#include <stdio.h>  // for printf, snprintf, fopen
#include <stdlib.h> // for malloc
#include "ast.h" // AST header
#include "parser.h" // for operator tokens (PLUS, ...), yyparse, yyin, yyerror
 
Cmd* root = 0;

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

Expr* ast_boolean(int v) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_BOOLEAN;
  node->attr.boolValue = v;
  return node;
}

Expr* ast_variable(char* name) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_VARIABLE;
  node->attr.varName = name;
  return node;
}

Expr* ast_string(char* value) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_STRING;
  node->attr.strValue = value;
  return node;
}

Cmd* ast_assign(char* var, Expr* expr) {
  Cmd* node = (Cmd*) malloc(sizeof(Cmd));
  node->kind = C_ASSIGN;
  node->attr.assign.var = var;
  node->attr.assign.expr = expr;
  return node;
}

Cmd* ast_if(Expr* cond, Cmd* then_branch, Cmd* else_branch) {
  Cmd* node = (Cmd*) malloc(sizeof(Cmd));
  node->kind = C_IF;
  node->attr.if_cmd.cond = cond;
  node->attr.if_cmd.then_branch = then_branch;
  node->attr.if_cmd.else_branch = else_branch;
  return node;
}

Cmd* ast_while(Expr* cond, Cmd* body) {
  Cmd* node = (Cmd*) malloc(sizeof(Cmd));
  node->kind = C_WHILE;
  node->attr.while_cmd.cond = cond;
  node->attr.while_cmd.body = body;
  return node;
}

Cmd* ast_block(Cmd** cmds, int count) {
  Cmd* node = (Cmd*) malloc(sizeof(Cmd));
  node->kind = C_BLOCK;
  node->attr.block.cmds = cmds;
  node->attr.block.count = count;
  return node;
}

Cmd* ast_block_add(Cmd* block, Cmd* cmd) {
  if (block == NULL || block->kind != C_BLOCK) {
    fprintf(stderr, "Error: ast_block_add called with non-block command\n");
    return NULL;
  }
  int new_count = block->attr.block.count + 1;
  block->attr.block.cmds = realloc(block->attr.block.cmds, new_count * sizeof(Cmd*));
  if (block->attr.block.cmds == NULL) {
    fprintf(stderr, "Error: Memory allocation failed in ast_block_add\n");
    return NULL;
  }
  block->attr.block.cmds[block->attr.block.count] = cmd;
  block->attr.block.count = new_count;
  return block;
}

Cmd* ast_write(Expr** expr, int count) {
  Cmd* node = (Cmd*) malloc(sizeof(Cmd));
  node->kind = C_WRITE;
  node->attr.write_cmd.expr = expr;
  node->attr.write_cmd.count = count;
  return node;
}

Cmd* ast_write_add(Cmd* write_cmd, Expr* expr) {
  if (write_cmd == NULL || write_cmd->kind != C_WRITE) {
    fprintf(stderr, "Error: ast_write_add called with non-write command\n");
    return NULL;
  }
  int new_count = write_cmd->attr.write_cmd.count + 1;
  write_cmd->attr.write_cmd.expr = realloc(write_cmd->attr.write_cmd.expr, new_count * sizeof(Expr*));
  if (write_cmd->attr.write_cmd.expr == NULL) {
    fprintf(stderr, "Error: Memory allocation failed in ast_write_add\n");
    return NULL;
  }
  write_cmd->attr.write_cmd.expr[write_cmd->attr.write_cmd.count] = expr;
  write_cmd->attr.write_cmd.count = new_count;
  return write_cmd;
}

Cmd* ast_read(char* var) {
  Cmd* node = (Cmd*) malloc(sizeof(Cmd));
  node->kind = C_READ;
  node->attr.read_cmd.var = var;
  return node;
}


/*
TODO add Table of symbols
*/


/* -----/----- AST printing ---------- */
 
/* Name of an operator, for printing.
   TODO: add the remaining operators (MINUS, MULT, DIV, AND, OR, ...)
   with the names used in your parser.bison */
static const char* op_name(int op) {
  switch (op) {
    case PLUS: return "+";
    case MINUS: return "-";
    case MULT: return "*";
    case DIVIDE: return "/";
    case DIV: return "DIV";
    case MOD: return "MOD";
    case AND: return "AND";
    case OR: return "OR";
    case NOT: return "NOT";
    case EQUAL: return "=";
    case NEQUAL: return "!=";
    case MINOR: return "<";
    case MINORN: return "<=";
    case GREATER: return ">";
    case GREATERN: return ">=";
    case ATRI: return ":=";
    default:   return "?";
  }
}
 
/* Prints the label of a single node (no children, no newline). */
static void print_label_Expr(Expr *e)
{
  switch (e->kind) {
    case E_INTEGER:
      printf("%d", e->attr.value);
      break;
    case E_OPERATION:
      printf("%s", op_name(e->attr.op.operator));
      break;
    case E_BOOLEAN:
      printf("%s", e->attr.boolValue ? "true" : "false");
      break;
    case E_VARIABLE:
      printf("%s", e->attr.varName);
      break;
    case E_STRING:
      printf("\"%s\"", e->attr.strValue);
      break;
    default:
      printf("(unknown node)");
  }
}

staac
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
void print_ast(Cmd* root) {
  print_label(root);
  printf("\n");
 
  if (root != 0 && root->kind == E_OPERATION) {
    print_ast_rec(root->attr, "", 0);
    print_ast_rec(root->attr, "", 1);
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
      // Other cases here ...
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