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
    Token* operator;
    Expr* right;
} UnaryExpr;

typedef struct
{
    Expr* left;
    Token* operator;
    Expr* right;
} BinaryExpr;

typedef struct
{
    Expr* expression;
} GroupingExpr;


// New for me, tagged union
struct Expr
{
    ExprType type;

    union
    {
        LiteralExpr literal;
        UnaryExpr unary;
        BinaryExpr binary;
        GroupingExpr grouping;
    } as;
};

Expr* create_literal_expr(Token* literal);
Expr* create_unary_expr(Token* operator, Expr* right);
Expr* create_binary_expr(Expr* left, Token* operator, Expr* right);
Expr* create_grouping_expr(Expr* expression);

void free_expr(Expr* expr);


#endif