#ifndef PARSER_H
#define PARSER_H

#include "expr.h"
#include "tokens.h"

void parser_init(DynArray_Tokens* tokens);
void parser_destroy();

Expr* parse();

#endif