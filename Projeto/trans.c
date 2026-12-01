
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
    case E_INTEGER:                                                                                //If integer expression
        emit_movei(dest, e->attr.value);                                                           //Calls the Instruction moveI
        break;
    case E_BOOLEAN:                                                                                //If Boolean expression
        emit_movei(dest, e->attr.boolValue);                                                       //Calls the Instruction moveI 
        break;
    case E_VARIABLE:{                                                                              //Variable expression
        int t = symtab_lookup(e->attr.varName);                                                    //Checks if the variable is in the symbol table and gets the temporary number
        if (t == -1) { 
            fprintf(stderr, "Error: variable '%s' not found in symbol table.\n", e->attr.varName); //error message if the variable is not found
            exit(EXIT_FAILURE);
        }
        emit_move(dest, t);                                                                        //Calls the Instruction move
        break;}
    case E_OPERATION:                                                                              //operation expression
        if (e->attr.op.operator == MINUS && e->attr.op.right == NULL) {                            //If the operation is a unary minus
            int operandTemp = newTemp();                                                           //Create a new temporary for the operand
            int zeroTemp = newTemp();                                                              //create a new temporary for zero
            emit_movei(zeroTemp, 0);                                                               //Move zero to the zeroTemp
            transExpr(e->attr.op.left, operandTemp);                                               //Translates the left operand to the operandTemp
            emit_op(MINUS, dest, zeroTemp, operandTemp);                                           //Emit the operation to subtract the operand from zero and store the result in dest
            popTemp(2);                                                                            //Pop the two temporaries used for the operation
        }
        else if (e->attr.op.operator == PLUS || e->attr.op.operator == MINUS || e->attr.op.operator == MULT || e->attr.op.operator == DIVIDE || e->attr.op.operator == DIV || e->attr.op.operator == MOD) {          //If the operation is a binary arithmetic operation
            int leftTemp = newTemp();                                                              //Create a new temporary for the left operand
            int rightTemp = newTemp();                                                             //Create a new temporary for the right operand
            transExpr(e->attr.op.left, leftTemp);                                                  //Translate the left operand to the leftTemp
            transExpr(e->attr.op.right, rightTemp);                                                //Translate the right operand to the rightTemp
            emit_op(e->attr.op.operator, dest, leftTemp, rightTemp);                               //Emit the operation to perform the arithmetic operation and store the result in dest
            popTemp(2);                                                                            //Pop the two temporaries used for the operation
        }
        else {                                                                                     //If the operation is a relational or logical operation
            int labelt = newLabel();                                                               //Create a new label for the true branch
            int labelf = newLabel();                                                               //Create a new label for the false branch
            int endLabel = newLabel();                                                             //Create a new label for the end of the operation
            transCond(e, labelt, labelf);                                                          //Translate the condition to the true and false labels
            emit_label(labelt);                                                                    //Emit the true label
            emit_movei(dest, 1);                                                                   //Emit the instruction to move 1 (true) to dest
            emit_jump(endLabel);                                                                   //Emit the instruction to jump to the end label
            emit_label(labelf);                                                                    //Emit the false label
            emit_movei(dest, 0);                                                                   //Emit the instruction to move 0 (false) to dest
            emit_label(endLabel);                                                                  //Emit the end label
        }
        break;
    case E_STRING:                                                                                 //If the expression is a string
            fprintf(stderr, "Error: strings aren't valid expressions outside write.\n");           //Error
            exit(EXIT_FAILURE);
        break;
    }
}

void transCmd(Cmd *c){
    switch (c->kind) {
        case C_ASSIGN: {                                                                          //If the command is an assignment
            Type ty = typeOf(c->attr.assign.expr);                                                //Get the type of the expression being assigned
            int t = symtab_lookup(c->attr.assign.var);                                            //Check if the variable being assigned to is already in the symbol table
            if (t == -1) {                                                                        //If the variable is not in the symbol table, insert it with a new temporary number and the type of the expression
                t = newTemp();                                                                    //Create a new temporary for the variable
                transExpr(c->attr.assign.expr, t);                                                //Translate the expression being assigned to the new temporary
                symtab_insert(c->attr.assign.var, t,ty);                                          //Insert the variable into the symbol table with the new temporary and type
            }
            else if (symtab_lookup_type(c->attr.assign.var) != ty){                               //If the variable is already in the symbol table, check if the type of the expression being assigned matches the type of the variable
                fprintf(stderr, "Error: Type mismatsh.\n");                                       //Error message if the types don't match
                exit(EXIT_FAILURE);
            }
            else {                                                                                //If the variable is already in the symbol table and the types match, translate the expression being assigned to the existing temporary for the variable
                transExpr(c->attr.assign.expr, t);                                                //Translate the expression being assigned to the existing temporary for the variable
            }
            break;
        }
        case C_BLOCK: {                                                                            //If the command is a block of commands
            for (int i = 0; i < c->attr.block.count; i++) {                                        //For each command in the block, translate it
                transCmd(c->attr.block.cmds[i]);                                                   //Translate the command 
            }
            break;
        }
        case C_IF: {                                                                               //If the command is an if statement
            Type ty = typeOf(c->attr.if_cmd.cond);                                                 //Get the type of the condition expression
            if(ty == TY_BOOL){                                                                     //If the type of the condition expression is boolean, translate the if statement
                if (c->attr.if_cmd.else_branch == NULL) {                                          //If there is no else branch, translate the if statement with only a then branch
                    int labelt = newLabel();                                                       //Create a new label for the then branch
                    int labelf = newLabel();                                                       //Create a new label for the else branch
                    transCond(c->attr.if_cmd.cond, labelt, labelf);                                //Translate the condition expression to the then and else labels
                    emit_label(labelt);                                                            //Emit the then label
                    transCmd(c->attr.if_cmd.then_branch);                                          //Translate the then branch command
                    emit_label(labelf);                                                            //Emit the else label
                } else {                                                                           //If there is an else branch, translate the if statement with both a then and else branch
                    int labelt = newLabel();                                                       //Create a new label for the then branch
                    int labelf = newLabel();                                                       //Create a new label for the else branch
                    int labelEnd = newLabel();                                                     //Create a new label for the end of the if statement
                    transCond(c->attr.if_cmd.cond, labelt, labelf);                                //Translate the condition expression to the then and else labels
                    emit_label(labelt);                                                            //Emit the then label
                    transCmd(c->attr.if_cmd.then_branch);                                          //Translate the then branch command
                    emit_jump(labelEnd);                                                           //Emit the instruction to jump to the end label
                    emit_label(labelf);                                                            //Emit the else label
                    transCmd(c->attr.if_cmd.else_branch);                                          //Translate the else branch command
                    emit_label(labelEnd);                                                          //Emit the end label
                }
            } 
            else {                                                                                 //If the type of the condition expression is not boolean, print an error message and exit the program
                fprintf(stderr, "Error: TypeMismatch.\n"); 
                exit(EXIT_FAILURE);
                }
            break;
        }
        case C_WHILE: {                                                                            //If the command is a while loop
            Type ty = typeOf(c->attr.while_cmd.cond);                                              //Get the type of the condition expression
            if (ty == TY_BOOL){                                                                    //If the type of the condition expression is boolean, translate the while loop
                int labelStart = newLabel();                                                       //Create a new label for the start of the while loop
                int labelEnd = newLabel();                                                         //Create a new label for the end of the while loop
                int labelBody = newLabel();                                                        //Create a new label for the body of the while loop
                emit_label(labelStart);                                                            //Emit the start label
                transCond(c->attr.while_cmd.cond, labelBody, labelEnd);                            //Translate the condition expression to the body and end labels
                emit_label(labelBody);                                                             //Emit the body label
                transCmd(c->attr.while_cmd.body);                                                  //Translate the body of the while loop
                emit_jump(labelStart);                                                             //Emit the instruction to jump back to the start of the while loop
                emit_label(labelEnd);                                                              //Emit the end label
            }
            else{                                                                                  //If the type of the condition expression is not boolean, print an error message and exit the program
                fprintf(stderr, "Error: TypeMismatch.\n");
                exit(EXIT_FAILURE);
            }
            break;
        }
        case C_WRITE: {                                                                            //If the command is a write statement
            for (int i = 0; i < c->attr.write_cmd.count; i++) {                                    //For each expression in the write statement, translate it and emit the appropriate write instruction
                Expr *e = c->attr.write_cmd.expr[i];                                               //Get the expression to be written
                Type ty = typeOf(e);                                                               //Get the type of the expression
                if (e->kind == E_STRING && ty == TY_STRING) {                                      //If the expression is a string, emit the instruction to write the string
                    emit_write_str(e->attr.strValue);                                              //Emit the instruction to write the string
                } else if (ty == TY_INT || ty == TY_BOOL){                                         //If the expression is an integer or boolean, translate it to a temporary and emit the instruction to write the integer
                    int t = newTemp();                                                             //Create a new temporary for the expression
                    transExpr(e, t);                                                               //Translate the expression to the temporary
                    emit_write_int(t);                                                             //Emit the instruction to write the integer
                    popTemp(1);                                                                    //Pop the temporary used for the expression
                }
            }
            break;
        }
        case C_READ: {                                                                             //If the command is a read statement
            int t = symtab_lookup(c->attr.read_cmd.var);                                           //Check if the variable being read into is already in the symbol table 
            if (t == -1) {                                                                         //If the variable is not in the symbol table, insert it with a new temporary number and type int
                t = newTemp();                                                                     //Create a new temporary for the variable
                symtab_insert(c->attr.read_cmd.var, t,TY_INT);                                     //Insert the variable into the symbol table with the new temporary and type int
            }
            else if (symtab_lookup_type(c->attr.read_cmd.var) != TY_INT){                          //If the variable is already in the symbol table, check if its type is int
                fprintf(stderr, "Error: TypeMismatch.\n");                                         //Error
                exit(EXIT_FAILURE);
            }
            emit_read(t);                                                                          //Emit the instruction to read into the temporary for the variable
            break;
        }
    }
}

void transCond(Expr *e, int labelt, int labelf){                                            
    if (e->kind == E_OPERATION && (e->attr.op.operator == AND || e->attr.op .operator == OR || e->attr.op.operator == NOT)) {    //If the expression is a logical operation (AND, OR, NOT)
        if (e->attr.op.operator == AND) {                                                                                        //If the operation is AND
            int midLabel = newLabel();                                                                                           //Create a new label for the middle of the AND operation
            transCond(e->attr.op.left, midLabel, labelf);                                                                        //Translate the left operand to the middle and false labels
            emit_label(midLabel);                                                                                                //Emit the middle label
            transCond(e->attr.op.right, labelt, labelf);                                                                         //Translate the right operand to the true and false labels
        } else if (e->attr.op.operator == OR) {                                                                                  //If the operation is OR
            int midLabel = newLabel();                                                                                           //Create a new label for the middle of the OR operation
            transCond(e->attr.op.left, labelt, midLabel);                                                                        //Translate the left operand to the true and middle labels
            emit_label(midLabel);                                                                                                //Emit the middle label
            transCond(e->attr.op.right, labelt, labelf);                                                                         //Translate the right operand to the true and false labels
        } else if (e->attr.op.operator == NOT) {                                                                                 //If the operation is NOT
            transCond(e->attr.op.left, labelf, labelt);                                                                          //Translate the operand to the false and true labels (swapping them)
        }
    } else {                                                                                                                     //If the expression is a relational operation (EQUAL, NEQUAL, MINOR, MINORN, GREATER, GREATERN) or a non-logical expression
        if (e->kind == E_OPERATION && (e->attr.op.operator == EQUAL || e->attr.op.operator == NEQUAL || e->attr.op.operator == MINOR || e->attr.op.operator == MINORN || e->attr.op.operator == GREATER || e->attr.op.operator == GREATERN)) {  //If the expression is a relational operation
            int leftTemp = newTemp();                                                                                            //Create a new temporary for the left operand
            int rightTemp = newTemp();                                                                                           //Create a new temporary for the right operand
            transExpr(e->attr.op.left, leftTemp);                                                                                //Translate the left operand to the leftTemp
            transExpr(e->attr.op.right, rightTemp);                                                                              //Translate the right operand to the rightTemp
            emit_cond(leftTemp, e->attr.op.operator, rightTemp, labelt, labelf);                                                 //Emit the instruction to perform the relational operation and jump to the appropriate label based on the result
            popTemp(2);
        }
        else {                                                                                                                   //If the expression is a non-logical expression (e.g., an integer, boolean, or variable)
            int temp = newTemp();                                                                                                //Create a new temporary for the expression
            int zeroTemp = newTemp();                                                                                            //Create a new temporary for zero
            transExpr(e, temp);                                                                                                  //Translate the expression to the temp
            emit_movei(zeroTemp, 0);                                                                                             //Move zero to the zeroTemp
            emit_cond(temp, NEQUAL, zeroTemp, labelt, labelf);                                                                   //Emit the instruction to check if the expression is not equal to zero and jump to the appropriate label based on the result
            popTemp(2);                                                                                                          //Pop the two temporaries used for the operation
        }

    }
}


void transDecls(void) {                                                                                                          //Function to translate declarations
  for (int i = 0; i < decls.count; i++) {                                                                                        //For each declaration in the list of declarations
    Decl d = decls.items[i];                                                                                                     //Get the current declaration
    if (symtab_lookup(d.name) != -1) {                                                                                           //Check if the variable is already in the symbol table
            fprintf(stderr, "Error: %s already declared.\n", d.name);                                                            //Error 
            exit(EXIT_FAILURE); 
        }
    int t = newTemp();                                                                                                           //Create a new temporary for the variable
    symtab_insert(d.name, t, d.type);                                                                                            //Insert the variable into the symbol table with the new temporary and its type
    emit_movei(t, 0);                                                                                                            //Initialize the variable to zero
  }
}