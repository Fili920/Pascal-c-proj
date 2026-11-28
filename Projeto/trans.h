#pragma once
#ifndef __trans_h__
#define __trans_h__
#include "ast.h"



void transExpr(Expr *e, int dest);
void transCond(Expr *e, int labelt, int labelf);
void transCmd(Cmd *c);
void transReadWrite(Cmd *c);

#endif