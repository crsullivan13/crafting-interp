#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

#include "ast_printer.h"

static void paranthesize(const char* name, int fields, ...) {
    va_list args;
    va_start(args, fields);

    printf("(%s", name);
    for ( int i = 0; i < fields; i++ ) {
        printf(" ");
        Expr* expr = va_arg(args, Expr*);
        switch (expr->type)
        {
        case EXPR_LITERAL:
            printf("%s", expr->as.literal.literal->lexeme);
            break;
        case EXPR_UNARY:
            paranthesize(expr->as.unary.operator->lexeme, 1, expr->as.unary.right);
            break;
        case EXPR_BINARY:
            paranthesize(expr->as.binary.operator->lexeme, 2, expr->as.binary.left, expr->as.binary.right);
            break;
        case EXPR_GROUPING:
            paranthesize("group", 1, expr->as.grouping.expression);
            break;
        default:
            break;
        }
    }
    printf(")");
    va_end(args);
}

void print(Expr* expr) {
    switch (expr->type)
    {
    case EXPR_LITERAL:
        printf("%s", expr->as.literal.literal->lexeme);
        break;
    case EXPR_UNARY:
        paranthesize(expr->as.unary.operator->lexeme, 1, expr->as.unary.right);
        break;
    case EXPR_BINARY:
        paranthesize(expr->as.binary.operator->lexeme, 2, expr->as.binary.left, expr->as.binary.right);
        break;
    case EXPR_GROUPING:
        paranthesize("group", 1, expr->as.grouping.expression);
        break;
    default:
        break;
    }
    printf("\n");
}