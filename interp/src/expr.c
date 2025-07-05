#include <stdlib.h>

#include "expr.h"

Expr* create_binary_expr(Expr* left, Token* operator, Expr* right) {
    Expr* expr = malloc(sizeof(Expr));
    expr->type = EXPR_BINARY;
    expr->as.binary.left = left;
    expr->as.binary.operator = operator;
    expr->as.binary.right = right;
    return expr;
}

Expr* create_literal_expr(Token* literal) {
    Expr* expr = malloc(sizeof(Expr));
    expr->type = EXPR_LITERAL;
    expr->as.literal.literal = literal;
    return expr;
}

void free_expr(Expr* expr) {
    if ( !expr ) {
        return;
    }
    
    switch (expr->type)
    {
    case EXPR_BINARY:
        free_expr(expr->as.binary.left);
        token_destroy(expr->as.binary.operator);
        free_expr(expr->as.binary.right);
        break;
    case EXPR_LITERAL:
        token_destroy(expr->as.literal.literal);
        break;
    default:
        break;
    }
}