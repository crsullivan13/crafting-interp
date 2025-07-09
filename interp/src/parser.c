#include "parser.h"

typedef struct
{
    DynArray_Tokens* tokens;
} Parser;

Parser parser;

void parser_init(DynArray_Tokens* tokens) {
    parser.tokens = tokens;
}