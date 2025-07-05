#ifndef EXPR_H
#define EXPR_H

#include "tokens.h"

typedef enum {
    EXPR_LITERAL,
    EXPR_UNARY,
    EXPR_BINARY,
    EXPR_GROUPING,
} ExprType;

typedef struct Expr Expr;

typedef struct
{
    Token* literal;
} LiteralExpr;

typedef struct
{
    Expr* left;
    Token* operator;
    Expr* right;
} BinaryExpr;

// New for me, tagged union
struct Expr
{
    ExprType type;

    union
    {
        BinaryExpr binary;
        LiteralExpr literal;
    } as;
};

Expr* create_binary_expr(Expr* left, Token* operator, Expr* right);
Expr* create_literal_expr(Token* literal);

void free_expr(Expr* expr);


#endif