#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokens.h"

IMPL_DYNARRAY(Tokens, TokenPtr);

// Tokens must be freed
Token* token_create(TokenType type, const char* lexeme, const char* literal, int line) {
    Token* token = malloc(sizeof(Token));
    token->type = type;
    token->lexeme = lexeme;
    token->literal = literal;
    token->line = line;

    return token;
}

void token_destroy(Token* token) {
    // handle EOF casee
    if ( strcmp("\0", token->lexeme) != 0 ) {
        free((void*)token->lexeme);
    }
    
    // this is NULL when nothing so this is fine
    free((void*)token->literal);
    free(token);
}

// Must free returned string
char* token_to_string(Token* token) {
    char* string = malloc(sizeof(char) * 50);

    snprintf(string, 50, "%s %s %s %d", token_type_to_string(token->type), token->lexeme, token->literal, token->line);

    return string;
}