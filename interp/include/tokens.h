#ifndef TOKENS_H
#define TOKENS_H

#include "token_type.h"

typedef struct
{
    TokenType type;
    const char* lexeme;
    const char* literal;
    int line;
} Token;

Token* token_create(TokenType type, const char* lexeme, const char* literal, int line);
void token_destroy(Token* token);

char* token_to_string(Token* token);

#endif
