#include <stdlib.h>

#include "expr.h"

Expr* create_literal_expr(Token* literal) {
    Expr* expr = malloc(sizeof(Expr));
    expr->type = EXPR_LITERAL;
    expr->as.literal.literal = literal;
    return expr;
}

Expr* create_unary_expr(Token* operator, Expr* right) {
    Expr* expr = malloc(sizeof(Expr));
    expr->type = EXPR_UNARY;
    expr->as.unary.operator = operator;
    expr->as.unary.right = right;
    return expr;
}

Expr* create_binary_expr(Expr* left, Token* operator, Expr* right) {
    Expr* expr = malloc(sizeof(Expr));
    expr->type = EXPR_BINARY;
    expr->as.binary.left = left;
    expr->as.binary.operator = operator;
    expr->as.binary.right = right;
    return expr;
}

Expr* create_grouping_expr(Expr* expression) {
    Expr* expr = malloc(sizeof(Expr));
    expr->type = EXPR_GROUPING;
    expr->as.grouping.expression = expression;
    return expr;
}

void free_expr(Expr* expr) {
    if ( !expr ) {
        return;
    }
    
    switch (expr->type)
    {
    case EXPR_LITERAL:
        free(expr->as.literal.literal);
        break;
    case EXPR_UNARY:
        token_destroy(expr->as.unary.operator);
        free_expr(expr->as.unary.right);
        break;
    case EXPR_BINARY:
        free_expr(expr->as.binary.left);
        token_destroy(expr->as.binary.operator);
        free_expr(expr->as.binary.right);
        break;
    case EXPR_GROUPING:
        free_expr(expr->as.grouping.expression);
        break;
    default:
        break;
    }
}