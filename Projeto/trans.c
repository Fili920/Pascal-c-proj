
#include <stdio.h>
#include <stdlib.h>
#include "trans.h"
#include "ast.h"
#include "code.h"
#include "symtab.h"
#include "parser.h"
#include "typecheck.h"



void transExpr(Expr *e, int dest){
    switch (e->kind) {                                               
    case E_INTEGER:                                                  //If integer expression
        emit_movei(dest, e->attr.value);                             //Calls the Instruction moveI
        break;
    case E_BOOLEAN:                                                  //If Boolean expression
        emit_movei(dest, e->attr.boolValue);                         //Calls the Instruction moveI 
        break;
    case E_VARIABLE:{
        int t = symtab_lookup(e->attr.varName);                      //Checks if the variable is in the 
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
            int labelt = newLabel();
            int labelf = newLabel();
            int endLabel = newLabel();
            transCond(e, labelt, labelf);
            emit_label(labelt);
            emit_movei(dest, 1);
            emit_jump(endLabel);
            emit_label(labelf);
            emit_movei(dest, 0);
            emit_label(endLabel);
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
            Type ty = typeOf(c->attr.assign.expr);  
            int t = symtab_lookup(c->attr.assign.var);
            if (t == -1) {
                t = newTemp();
                transExpr(c->attr.assign.expr, t);
                symtab_insert(c->attr.assign.var, t,ty);
            }
            else if (symtab_lookup_type(c->attr.assign.var) != ty){
                fprintf(stderr, "Error: Type mismatsh.\n");
                exit(EXIT_FAILURE);
            }
            else {
                transExpr(c->attr.assign.expr, t);
            }
            break;
        }
        case C_BLOCK: {
            for (int i = 0; i < c->attr.block.count; i++) {
                transCmd(c->attr.block.cmds[i]);
            }
            break;
        }
        case C_IF: {
            Type ty = typeOf(c->attr.if_cmd.cond);
            if(ty == TY_BOOL){
                if (c->attr.if_cmd.else_branch == NULL) {
                    int labelt = newLabel();
                    int labelf = newLabel();
                    transCond(c->attr.if_cmd.cond, labelt, labelf);
                    emit_label(labelt);
                    transCmd(c->attr.if_cmd.then_branch);
                    emit_label(labelf);
                } else {
                    int labelt = newLabel();
                    int labelf = newLabel();
                    int labelEnd = newLabel();
                    transCond(c->attr.if_cmd.cond, labelt, labelf);
                    emit_label(labelt);
                    transCmd(c->attr.if_cmd.then_branch);
                    emit_jump(labelEnd);
                    emit_label(labelf);
                    transCmd(c->attr.if_cmd.else_branch);
                    emit_label(labelEnd);
                }
            }
            else {
                fprintf(stderr, "Error: TypeMismatch.\n");
                exit(EXIT_FAILURE);
                }
            break;
        }
        case C_WHILE: {
            Type ty = typeOf(c->attr.while_cmd.cond);
            if (ty == TY_BOOL){
                int labelStart = newLabel();
                int labelEnd = newLabel();
                int labelBody = newLabel();
                emit_label(labelStart);
                transCond(c->attr.while_cmd.cond, labelBody, labelEnd);
                emit_label(labelBody);
                transCmd(c->attr.while_cmd.body);
                emit_jump(labelStart);
                emit_label(labelEnd);
            }
            else{
                fprintf(stderr, "Error: TypeMismatch.\n");
                exit(EXIT_FAILURE);
            }
            break;
        }
        case C_WRITE: {
            for (int i = 0; i < c->attr.write_cmd.count; i++) {
                Expr *e = c->attr.write_cmd.expr[i];
                Type ty = typeOf(e);
                if (e->kind == E_STRING && ty == TY_STRING) {
                    emit_write_str(e->attr.strValue);
                } else if (ty == TY_INT || ty == TY_BOOL){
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
                symtab_insert(c->attr.read_cmd.var, t,TY_INT);
            }
            else if (symtab_lookup_type(c->attr.read_cmd.var) != TY_INT){
                fprintf(stderr, "Error: TypeMismatch.\n");
                exit(EXIT_FAILURE);
            }
            emit_read(t);
            break;
        }
    }
}

void transCond(Expr *e, int labelt, int labelf){
    if (e->kind == E_OPERATION && (e->attr.op.operator == AND || e->attr.op.operator == OR || e->attr.op.operator == NOT)) {
        if (e->attr.op.operator == AND) {
            int midLabel = newLabel();
            transCond(e->attr.op.left, midLabel, labelf);
            emit_label(midLabel);
            transCond(e->attr.op.right, labelt, labelf);
        } else if (e->attr.op.operator == OR) {
            int midLabel = newLabel();
            transCond(e->attr.op.left, labelt, midLabel);
            emit_label(midLabel);
            transCond(e->attr.op.right, labelt, labelf);
        } else if (e->attr.op.operator == NOT) {
            transCond(e->attr.op.left, labelf, labelt);
        }
    } else {
        if (e->kind == E_OPERATION && (e->attr.op.operator == EQUAL || e->attr.op.operator == NEQUAL || e->attr.op.operator == MINOR || e->attr.op.operator == MINORN || e->attr.op.operator == GREATER || e->attr.op.operator == GREATERN)) {
            int leftTemp = newTemp();
            int rightTemp = newTemp();
            transExpr(e->attr.op.left, leftTemp);
            transExpr(e->attr.op.right, rightTemp);
            emit_cond(leftTemp, e->attr.op.operator, rightTemp, labelt, labelf);
            popTemp(2);
        }
        else {
            int temp = newTemp();
            int zeroTemp = newTemp();
            transExpr(e, temp);
            emit_movei(zeroTemp, 0);
            emit_cond(temp, NEQUAL, zeroTemp, labelt, labelf);
            popTemp(2);
        }

    }
}


void transDecls(void) {
  for (int i = 0; i < decls.count; i++) {
    Decl d = decls.items[i];
    if (symtab_lookup(d.name) != -1) {
            fprintf(stderr, "Error: %s already declared.\n", d.name);
            exit(EXIT_FAILURE); 
        }
    int t = newTemp();           
    symtab_insert(d.name, t, d.type);
    emit_movei(t, 0); 
  }
}