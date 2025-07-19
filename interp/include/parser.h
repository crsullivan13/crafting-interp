#ifndef PARSER_H
#define PARSER_H

#include "tokens.h"

void parser_init(DynArray_Tokens* tokens);
void parser_destroy();

#endif