#pragma once
#ifndef __trans_h__
#define __trans_h__
#include "ast.h"



void transExpr(Expr *e, int dest);                          //Trasform an ast expression to three-address code
void transCond(Expr *e, int labelt, int labelf);            //Transforms an ast Condition to three-address code
void transCmd(Cmd *c);                                      //Transforms an ast Comand to three-address code
void transDecls(void);                                      //Process the declarations in the AST and insert them into the symbol table

#endif