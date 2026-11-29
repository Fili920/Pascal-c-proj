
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

void transCmd(Cmd *c){
    switch (c->kind) {
        case C_ASSIGN: {    
            int t = symtab_lookup(c->attr.assign.var);
            if (t == -1) {
                t = newTemp();
                transExpr(c->attr.assign.expr, t);
                symtab_insert(c->attr.assign.var, t);
            }
            else {
                transExpr(c->attr.assign.expr, t);
            }
            break;
        }
        case C_BLOCK: {
            for (int i = 0; i < c->attr.block.count; i++) {
                transcmd(c->attr.block.cmds[i]);
            }
            break;
        }
        case C_IF: {
            //TODO
            break;
        }
        case C_WHILE: {
            //TODO
            break;
        }
        case C_WRITE: {
            for (int i = 0; i < c->attr.write_cmd.count; i++) {
                Expr *e = c->attr.write_cmd.expr[i];
                if (e->kind == E_STRING) {
                    emit_write_str(e->attr.strValue);
                } else {
                    int t = newTemp();
                    transExpr(e, t);
                    emit_write_int(t);
                    popTemp(1);
                }
            }
            break;
        }
        case C_READ: {
            int t = symtab_lookup(c->attr.read_cmd.var);
            if (t == -1) { 
                t = newTemp();
                symtab_insert(c->attr.read_cmd.var, t);
            }
            else {
                emit_read(t);
            }
            break;
        }
    }
}