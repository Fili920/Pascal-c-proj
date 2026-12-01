// AST constructor functions
 
#include <stdio.h>  // for printf, snprintf, fopen
#include <stdlib.h> // for malloc
#include "ast.h" // AST header
#include "parser.h" // for operator tokens (PLUS, ...), yyparse, yyin, yyerror
 
Cmd* root = 0;

DeclList decls = { NULL, 0 };           

static char **pending = NULL;
static int pending_count = 0;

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

void ast_add_waiting_type(char* name) {
  pending = realloc(pending, (pending_count + 1) * sizeof(char*));
  pending[pending_count++] = name;
}

void ast_add_decl(Type type) {
  for (int i = 0; i < pending_count; i++) {
    decls.items = realloc(decls.items, (decls.count + 1) * sizeof(Decl));
    decls.items[decls.count].name = pending[i];
    decls.items[decls.count].type = type;
    decls.count++;
  }
  pending_count = 0;
}


/* -----/----- AST printing ---------- */
 
/* Name of an operator, for printing.*/
const char* op_name(int op) {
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
    case NEQUAL: return "<>";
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

static void print_label_cmd(Cmd *cmd)
{
  switch (cmd->kind) {
    case C_ASSIGN:
      printf("ASSIGN %s", cmd->attr.assign.var);
      break;
    case C_IF:
      printf("IF");
      break;
    case C_WHILE:
      printf("WHILE");
      break;
    case C_BLOCK:
      printf("BLOCK");
      break;
    case C_WRITE:
      printf("WRITE");
      break;
    case C_READ:
      printf("READ %s", cmd->attr.read_cmd.var);
      break;
    default:
      printf("(unknown command)");
  }
}

/* Recursive helper.
   prefix  - indentation accumulated from the ancestors
   is_last - 1 if this node is the last child of its parent */
static void print_ast_rec_Expr(Expr *e, const char *prefix, int is_last)
{
  char child_prefix[256];
 
  printf("%s%s", prefix, is_last ? "`-- " : "|-- ");
  print_label_Expr(e);
  printf("\n");
 
  switch (e->kind) {
    case E_OPERATION:
      snprintf(child_prefix, sizeof(child_prefix), "%s%s",
               prefix, is_last ? "    " : "|   ");
      if (e->attr.op.right == NULL) {
        print_ast_rec_Expr(e->attr.op.left, child_prefix, 1);
      }
      else {
      print_ast_rec_Expr(e->attr.op.left, child_prefix, 0);
      print_ast_rec_Expr(e->attr.op.right, child_prefix, 1);
      }
      break;
  default:
      // No children to print for other kinds
      break;
  }
}

static void print_ast_rec_cmd(Cmd *cmd, const char *prefix, int is_last)
{
  char child_prefix[256];
 
  printf("%s%s", prefix, is_last ? "`-- " : "|-- ");
  print_label_cmd(cmd);
  printf("\n");
 
  snprintf(child_prefix, sizeof(child_prefix), "%s%s",
           prefix, is_last ? "    " : "|   ");
 
  switch (cmd->kind) {
    case C_ASSIGN:
      print_ast_rec_Expr(cmd->attr.assign.expr, child_prefix, 1);
      break;
    case C_IF:
      print_ast_rec_Expr(cmd->attr.if_cmd.cond, child_prefix, 0);
      print_ast_rec_cmd(cmd->attr.if_cmd.then_branch, child_prefix, 0);
      if (cmd->attr.if_cmd.else_branch != NULL) {
        print_ast_rec_cmd(cmd->attr.if_cmd.else_branch, child_prefix, 1);
      }
      break;
    case C_WHILE:
      print_ast_rec_Expr(cmd->attr.while_cmd.cond, child_prefix, 0);
      print_ast_rec_cmd(cmd->attr.while_cmd.body, child_prefix, 1);
      break;
    case C_BLOCK:
      for (int i = 0; i < cmd->attr.block.count; i++) {
        print_ast_rec_cmd(cmd->attr.block.cmds[i], child_prefix,
                          i == cmd->attr.block.count - 1);
      }
      break;
    case C_WRITE:
      for (int i = 0; i < cmd->attr.write_cmd.count; i++) {
        print_ast_rec_Expr(cmd->attr.write_cmd.expr[i], child_prefix,
                           i == cmd->attr.write_cmd.count - 1);
      }
      break;
    case C_READ:
      // READ command has no children to print
      break;
    default:
      printf("%s(unknown command kind)\n", child_prefix);
  }
}

/* Prints the abstract syntax tree rooted at 'root'. */
void print_ast(Cmd* root) {
 
  if (root != 0) {
    print_ast_rec_cmd(root, "", 1);
  }
}
 
 