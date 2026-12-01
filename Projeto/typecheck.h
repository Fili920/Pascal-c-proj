#pragma once
#ifndef __type_check_h__
#define __type_check_h__

#include "symtab.h"
#include "ast.h"



Type typeOf(Expr *e);                        //Returns the type of an expression, or -1 if the expression is invalid

#endif