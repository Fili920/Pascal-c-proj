
#include <stdio.h>
#include <stdlib.h>
#include "typecheck.h"
#include "symtab.h"
#include "parser.h"


Type typeOf(Expr *e){
    switch (e->kind){                                                                               
    case E_INTEGER :                                                                                                //If integer expression
        return (TY_INT);                                                                                            //return the type TY_INT
    case E_BOOLEAN :                                                                                                //If boolean expression
        return (TY_BOOL);                                                                                           //return the type TY_BOOL
    case E_VARIABLE :                                                                                               //If variable expression 
        if (symtab_lookup(e->attr.varName) != -1){return symtab_lookup_type(e->attr.varName);}                      //If the variable is in the symbol table, return its type
        else {                                                                                                      //If the variable is not in the symbol table
            fprintf(stderr, "Error: variable '%s' not declared.\n", e->attr.varName);                               //Error
            exit(EXIT_FAILURE);
        }
    case E_OPERATION:                                                                                                //If operation expression
        if (e->attr.op.operator == MINUS && e->attr.op.right == NULL){                                               //If the operation is an unary minus (the parser passes the right as null for uminus)
            Type tyl = typeOf(e->attr.op.left);                                                                      //Get the type of the left operand
            if (tyl == TY_INT){                                                                                      //If the left operand is a integer
                return(TY_INT);                                                                                      //Return the type TY_INT
            }
        }            
        else if(e->attr.op.operator == PLUS || e->attr.op.operator == MINUS || e->attr.op.operator == MULT || e->attr.op.operator == DIVIDE || e->attr.op.operator == DIV || e->attr.op.operator == MOD){      //If the operation is a binary arithmetic operation
            Type tyl = typeOf(e->attr.op.left);                                                                     //Get the type of the left operand
            Type tyr = typeOf(e->attr.op.right);                                                                    //Get the type of the right operand
            if (tyl == TY_INT && tyr == TY_INT){                                                                    //If the left and right operands are integers
                return(TY_INT);                                                                                     //Return the type TY_INT
            }
            else {                                                                                                 
            fprintf(stderr, "Error: TypeMismatch.\n");                                                              //Error
            exit(EXIT_FAILURE);
            }
        }
        else {                                                                                                                      
            if (e->attr.op.operator == GREATER || e->attr.op.operator == MINOR || e->attr.op.operator == GREATERN || e->attr.op.operator == MINORN){          //If the operation is a relational operation (except = and <>)
                Type tyl = typeOf(e->attr.op.left);                                                                 //Get the type of the left operand
                Type tyr = typeOf(e->attr.op.right);                                                                //Get the type of the right operand
                if (tyl == TY_INT && tyr == TY_INT){                                                                //If the left and right operands are integers
                    return(TY_BOOL);                                                                                //Return the type TY_BOOL
                }
            } 
            else if (e->attr.op.operator == AND || e->attr.op.operator == OR){                                      //If the operation is AND or an OR
                Type tyl = typeOf(e->attr.op.left);                                                                 //Get the type of the left operand
                Type tyr = typeOf(e->attr.op.right);                                                                //Get the type of the right operand
                if (tyl == TY_BOOL && tyr == TY_BOOL){                                                              //If the left and right operands are boolean
                    return(TY_BOOL);                                                                                //Return the type TY_BOOL
                }
            }
            else if (e->attr.op.operator == NOT){                                                                   //If the operation is NOT (the parser passes the right as null for uminus)
                Type tyl = typeOf(e->attr.op.left);                                                                 //Get the type of the left operand
                if (tyl == TY_BOOL){                                                                                //If the left operand is a boolean
                    return(TY_BOOL);                                                                                //Return the type TY_BOOL
                }
            }
            else if (e->attr.op.operator == EQUAL || e->attr.op.operator == NEQUAL){                                //If the operation is a = or <>
                Type tyl = typeOf(e->attr.op.left);                                                                 //Get the type of the left operand
                Type tyr = typeOf(e->attr.op.right);                                                                //Get the type of the right operand
                if (tyl == tyr){                                                                                    //If the left and right operands are the same type
                    return(TY_BOOL);                                                                                //Return the type TY_BOOL
                }
            }
        }
        fprintf(stderr, "Error: TypeMismatch.\n");                                                                  //No rules reached, Error 
        exit(EXIT_FAILURE);
    case E_STRING :                                                                                                 //If string expression
        return(TY_STRING);                                                                                          //Return the type TY_STRING
    default:
        break;
    }
    return(-1);
}