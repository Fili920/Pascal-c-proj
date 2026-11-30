
#include <stdio.h>
#include <stdlib.h>
#include "typecheck.h"
#include "symtab.h"
#include "parser.h"


Type typeOf(Expr *e){
    switch (e->kind){
    case E_INTEGER :
        return (TY_INT);
    case E_BOOLEAN :
        return (TY_BOOL);
    case E_VARIABLE :
        if (symtab_lookup(e->attr.varName) != -1){return symtab_lookup_type(e->attr.varName);}
        else {
            fprintf(stderr, "Error: variable '%s' not declared.\n", e->attr.varName);
            exit(EXIT_FAILURE);
        }
    case E_OPERATION:               
        if(e->attr.op.operator == PLUS || e->attr.op.operator == MINUS || e->attr.op.operator == MULT || e->attr.op.operator == DIVIDE || e->attr.op.operator == DIV || e->attr.op.operator == MOD){
            Type tyl = typeOf(e->attr.op.left);
            Type tyr = typeOf(e->attr.op.right);
            if (tyl == TY_INT && tyr == TY_INT){
                return(TY_INT);
            }
        }
        else if (e->attr.op.operator == MINUS && e->attr.op.right == NULL){
            return(TY_INT);
        }
        else {
            return(TY_BOOL);
        }
    case E_STRING :
        return(TY_STRING);
    default:
        break;
    }
    return(-1);
}