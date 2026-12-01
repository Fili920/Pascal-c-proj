#pragma once
#ifndef __type_check_h__
#define __type_check_h__

#include "symtab.h"
#include "ast.h"



Type typeOf(Expr *e);                        //Returns the type of an expression, Exits with an error on a type mismatch, returns -1 only for an unknown node.

#endif