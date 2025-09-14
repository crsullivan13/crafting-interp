#include <stdarg.h>
#include <stdbool.h>

#include "parser.h"
#include "util.h"

// “expression     → equality ;
// equality       → comparison ( ( "!=" | "==" ) comparison )* ;
// comparison     → term ( ( ">" | ">=" | "<" | "<=" ) term )* ;
// term           → factor ( ( "-" | "+" ) factor )* ;
// factor         → unary ( ( "/" | "*" ) unary )* ;
// unary          → ( "!" | "-" ) unary
//                | primary ;
// primary        → NUMBER | STRING | "true" | "false" | "nil"
//                | "(" expression ")" ;”

typedef struct
{
    DynArray_Tokens* tokens;
    int current;

    bool had_error;
    bool panic_mode;
} Parser;

Parser parser;

static Expr* expression();

static Token* peek() {
    return parser.tokens->items[parser.current];
}

static bool is_at_end() {
    return peek()->type == TOKEN_EOF;
}

static Token* previous() {
    return parser.tokens->items[parser.current - 1];
}

static void advance() {
    if ( is_at_end() )
        return;
    ++parser.current;
}

static bool check(TokenType type) {
    if ( is_at_end() )
        return false;
    return type == parser.tokens->items[parser.current]->type;
}

static void parse_error(Token* token, const char* message) {
    if ( parser.panic_mode ) {
        return;
    }
    error(token->line, message);
    parser.had_error = true;
    parser.panic_mode = true;
}

static void consume(TokenType type, const char* message) {
    if ( check(type) ) {
        advance();
        return;
    }

    parse_error(peek(), message);
}

static bool match(int count, ...) {
    va_list args;
    va_start(args, count);

    for ( int i = 0; i < count; i++ ) {
        if ( check(va_arg(args, TokenType)) ) {
            advance();
            va_end(args);
            return true;
        }
    }

    va_end(args);
    return false;
}

static Expr* primary() {
    if ( match(5, TRUE, FALSE, NIL, NUMBER, STRING) )
        return create_literal_expr(previous());

    if ( match(1, LEFT_PAREN) ) {
        Expr* expr = expression();
        consume(RIGHT_PAREN, "Expect \')\' after expression.");
        if ( parser.had_error ) {
            return NULL;
        }
        return create_grouping_expr(expr);
    }

    parse_error(peek(), "Expect expression.");
    return NULL;
}

static Expr* unary() {
    if ( match(2, BANG, MINUS) ) {
        Token* operator = previous();
        Expr* right = unary();
        return create_unary_expr(operator, right);
    }

    return primary();
}

static Expr* factor() {
    Expr* expr = unary();

    while ( match(2, SLASH, STAR) ) {
        Token* operator = previous();
        Expr* right = unary();
        expr = create_binary_expr(expr, operator, right);
    }
    
    return expr;
}

static Expr* term() {
    Expr* expr = factor();

    while ( match(2, MINUS, PLUS) ) {
        Token* operator = previous();
        Expr* right = factor();
        expr = create_binary_expr(expr, operator, right);
    }
    
    return expr;
}

static Expr* comparison() {
    Expr* expr = term();

    while ( match(4, GREATER, GREATER_EQUAL, LESS, LESS_EQUAL) ) {
        Token* operator = previous();
        Expr* right = term();
        expr = create_binary_expr(expr, operator, right);
    }
    
    return expr;
}

static Expr* equality() {
    Expr* expr = comparison();

    while ( match(2, BANG_EQUAL, EQUAL_EQUAL) ) {
        Token* operator = previous();
        Expr* right = comparison();
        expr = create_binary_expr(expr, operator, right);
    }

    return expr;
}

static Expr* expression() {
    return equality();
}

void parser_init(DynArray_Tokens* tokens) {
    parser.tokens = tokens;
    parser.current = 0;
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

Expr* parse() {
    return expression();
}