#ifndef TOKENS_H
#define TOKENS_H

#include "token_type.h"
#include "dynamic_array.h"

typedef struct
{
    TokenType type;
    const char* lexeme;
    const char* literal;
    int line;
} Token;

// TODO: TokenPtr and token array should be handled by Tokens.h/c I think so anyone can access a token array
typedef Token* TokenPtr;
DEFINE_DYNARRAY(Tokens, TokenPtr);
FORWARD_DYNARRAY(Tokens,TokenPtr); 

Token* token_create(TokenType type, const char* lexeme, const char* literal, int line);
void token_destroy(Token* token);

char* token_to_string(Token* token);

#endif
