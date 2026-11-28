
#include <stdio.h>
#include <stdlib.h>
#include "trans.h"
#include "ast.h"
#include "code.h"
#include "symtab.h"
#include "parser.h"



void transExpr(Expr *e, int dest){
    switch (e->kind) {
    case E_INTEGER:
        emit_movei(dest, e->attr.value);
        break;
    case E_BOOLEAN:
        emit_movei(dest, e->attr.boolValue);
        break;
    case E_VARIABLE:{
        int t = symtab_lookup(e->attr.varName);
        if (t == -1) {
            fprintf(stderr, "Error: variable '%s' not found in symbol table.\n", e->attr.varName);
            exit(EXIT_FAILURE);
        }
        emit_move(dest, t);
        break;}
    case E_OPERATION:
        if (e->attr.op.operator == MINUS && e->attr.op.right == NULL) {
            int operandTemp = newTemp();
            int zeroTemp = newTemp();
            emit_movei(zeroTemp, 0);
            transExpr(e->attr.op.left, operandTemp);
            emit_op(MINUS, dest, zeroTemp, operandTemp);
            popTemp(2);
        }
        else if (e->attr.op.operator == PLUS || e->attr.op.operator == MINUS || e->attr.op.operator == MULT || e->attr.op.operator == DIVIDE || e->attr.op.operator == DIV || e->attr.op.operator == MOD) {
            int leftTemp = newTemp();
            int rightTemp = newTemp();
            transExpr(e->attr.op.left, leftTemp);
            transExpr(e->attr.op.right, rightTemp);
            emit_op(e->attr.op.operator, dest, leftTemp, rightTemp);
            popTemp(2);
        }
        else {
            //TODO comparisons and logical operations
        }
        break;
    case E_STRING:
            fprintf(stderr, "Error: strings aren't valid expressions outside write.\n");
            exit(EXIT_FAILURE);
        break;
    }
}

void transExpr(Expr *e, int dest){
    //TODO
}