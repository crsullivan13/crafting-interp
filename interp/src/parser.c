#include "parser.h"

typedef struct
{
    DynArray_Tokens* tokens;
} Parser;

Parser parser;

void parser_init(DynArray_Tokens* tokens) {
    parser.tokens = tokens;
}

void parser_destroy() {
    if ( parser.tokens == NULL ) {
        return;
    }

    for ( int i = 0; i < parser.tokens->num_items; i++ ) {
        token_destroy(parser.tokens->items[i]);
    }

    Tokens_array_destroy(parser.tokens);
}