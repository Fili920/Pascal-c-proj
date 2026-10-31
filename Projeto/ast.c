// AST constructor functions

#include <stdlib.h> // for malloc
#include "ast.h" // AST header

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

void ast_print_tree(Expr* node, int level, char* prefix) {
    if (node == NULL)
        return;

    // Imprimir indentação
    for (int i = 0; i < level; i++)
        printf("    ");

    printf("%s", prefix);

    if (node->kind == E_INTEGER) {
        printf("INTEGER (%d)\n", node->attr.value);
    }

    else if (node->kind == E_OPERATION) {
        char op;

        switch (node->attr.op.operator) {
            case '+': op = '+'; break;
            case '-': op = '-'; break;
            case '*': op = '*'; break;
            case '/': op = '/'; break;
            default: op = '?'; break;
        }

        printf("OPERATOR (%c)\n", op);

        ast_print_tree(node->attr.op.left, level + 1, "|-- LEFT: ");
        ast_print_tree(node->attr.op.right, level + 1, "|-- RIGHT: ");
    }
}
