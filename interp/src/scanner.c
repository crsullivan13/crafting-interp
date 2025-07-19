#include <stdio.h>

#include "scanner.h"
#include "util.h"
#include "dynamic_array.h"
#include "token_type.h"

typedef struct
{
    DynArray_Tokens* tokens;

    const char* end;
    const char* start;
    const char* current;
    uint64_t line;
    bool had_error;
} Scanner;

Scanner scanner;

static bool is_at_end() {
    return *scanner.current == '\0';
}

static void advance() {
    scanner.current++;
}

static void add_token(TokenType type, const char* lexeme, const char* literal) {
    add_TokenPtr_to_array(scanner.tokens, token_create(type, lexeme, literal, scanner.line));
}

static void add_token_nolit(TokenType type, const char* lexeme) {
    add_token(type, lexeme, NULL);
}

static char peek() {
    if ( is_at_end() ) {
        return '\0';
    }

    return *scanner.current;
}

static bool match(char expected) {
    if ( is_at_end() ) {
        return false;
    }

    if ( expected != peek()) {
        return false;
    }

    advance();
    return true;
}

static char peek_next() {
    if ( ( scanner.current + 1 ) >= scanner.end ) {
        return '\0';
    }

    return *( scanner.current + 1 );
}

static void string() {
    while( peek() != '"' && !is_at_end() ) {
        if ( peek() == '\n' ) {
            scanner.line++;
        }
        advance();
    }

    if ( is_at_end() ) {
        error(scanner.line, "Unterminated string.");
        scanner.had_error = true;
    }

    advance();

    add_token(STRING, substr(scanner.start + 1, scanner.current - 1), substr(scanner.start, scanner.current));
}

static bool is_digit(char c) {
    return ( c >= '0' ) && ( c <= '9' );
}

static void number() {
    while ( is_digit(peek()) ) {
        advance();
    }

    if ( peek() == '.' && is_digit(peek_next()) ) {
        advance();

        while ( is_digit(peek()) ) {
            advance();
        }
    }

    char* literal = substr(scanner.start, scanner.current);
    add_token(NUMBER, literal, substr(scanner.start, scanner.current));
}

static bool is_alpha(char c) {
    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || c == '_';
}

static bool is_alpha_numeric(char c) {
    return is_alpha(c) || is_digit(c);
}

static TokenType checkKeyword(int start, int length, const char* text, TokenType type) {
    if ( ( scanner.current - scanner.start == start + length ) && strncmp(scanner.start + start, text, length) == 0 ) {
        return type;
    }

    return IDENTIFIER;
}

static TokenType keyword_find(char* text) {
    switch (text[0])
    {
    case 'a':
        return checkKeyword(1, 2, "nd", AND);
        break;
    case 'c':
        return checkKeyword(1, 4, "lass", CLASS);
        break;
    case 'e':
        return checkKeyword(1, 3, "lse", ELSE);
        break;
    case 'f':
        if ( text[1] == 'a' ) {
            return checkKeyword(1, 4, "alse", FALSE);
        } else if ( text[1] == 'o') {
            return checkKeyword(1, 2, "or", FOR);
        } else {
            return checkKeyword(1, 2, "un", FUN);
        }
        break;
    case 'i':
        return checkKeyword(1, 1, "f", IF);
        break;
    case 'n':
        return checkKeyword(1, 2, "il", NIL);
        break;
    case 'o':
        return checkKeyword(1, 1, "r", OR);
        break;
    case 'p':
        return checkKeyword(1, 4, "rint", PRINT);
        break;
    case 'r':
        return checkKeyword(1, 5, "eturn", RETURN);
        break;
    case 's':
        return checkKeyword(1, 4, "uper", SUPER);
        break;
    case 't':
        if ( text[1] == 'h' ) {
            return checkKeyword(1, 3, "his", THIS);
        } else {
            return checkKeyword(1, 3, "rue", TRUE);
        }
        break;
    case 'v':
        return checkKeyword(1, 2, "ar", VAR);
        break;
    case 'w':
        return checkKeyword(1, 4, "hile", WHILE);
        break;
    default:
        return IDENTIFIER;
        break;
    }
}

static void identifier() {
    while( is_alpha_numeric(peek()) ) {
        advance();
    }

    char* text = substr(scanner.start, scanner.current);
    TokenType type = keyword_find(text);
    if ( type == TOKEN_TYPE_COUNT ) {
        type = IDENTIFIER;
    }
    add_token_nolit(type, text);
}

static void scan_token() {
    advance();
    char c = *scanner.start;
    TokenType type = TOKEN_EOF;
    switch ( c )
    {
    case '(':
        add_token_nolit(LEFT_PAREN, substr(scanner.start, scanner.current));
        break;
    case ')':
        add_token_nolit(RIGHT_PAREN, substr(scanner.start, scanner.current));
        break;
    case '{':
        add_token_nolit(LEFT_BRACE, substr(scanner.start, scanner.current));
        break;
    case '}':
        add_token_nolit(RIGHT_BRACE, substr(scanner.start, scanner.current));
        break;
    case ',':
        add_token_nolit(COMMA, substr(scanner.start, scanner.current));
        break;
    case '.':
        add_token_nolit(DOT, substr(scanner.start, scanner.current));
        break;
    case '-':
        add_token_nolit(MINUS, substr(scanner.start, scanner.current));
        break;
    case '+':
        add_token_nolit(PLUS, substr(scanner.start, scanner.current));
        break;
    case ';':
        add_token_nolit(SEMICOLON, substr(scanner.start, scanner.current));
        break;
    case '/':
        if ( match('/') ) {
            while ( peek() != '\n' && !is_at_end() ) {
                advance();
            }
        } else {
            add_token_nolit(SLASH, substr(scanner.start, scanner.current));
        }
        break;
    case '*':
        add_token_nolit(STAR, substr(scanner.start, scanner.current));
        break;
    case '!':
        type = match('=') ? BANG_EQUAL : BANG;
        add_token_nolit(type, substr(scanner.start, scanner.current));
        break;
    case '=':
        type = match('=') ? EQUAL_EQUAL : EQUAL;
        add_token_nolit(type, substr(scanner.start, scanner.current));
        break;
    case '>':
        type = match('=') ? GREATER_EQUAL : GREATER;
        add_token_nolit(type, substr(scanner.start, scanner.current));
        break;
    case '<':
        type = match('=') ? LESS_EQUAL : LESS;
        add_token_nolit(type, substr(scanner.start, scanner.current));
        break;
    case ' ':
    case '\r':
    case '\t':
        break;
    case '\n':
        scanner.line++;
        break;
    case '"':
        string();
        break;
    default:
        if ( is_digit(c) ) {
            number();
        } else if ( is_alpha(c) ) {
            identifier();
        } else {
            error(scanner.line, "Unexpected character.");
            scanner.had_error = true;
        }
        break;
    }
}

void scanner_init(uint64_t source_size, const char* source) {
    scanner.tokens = Tokens_array_create(source_size);

    scanner.end = source_size + source;
    scanner.current = source;
    scanner.start = source;
    scanner.line = 1;
    scanner.had_error = false;
}

void scanner_destroy() {
    if ( scanner.tokens == NULL ) {
        return;
    }

    for ( int i = 0; i < scanner.tokens->num_items; i++ ) {
        token_destroy(scanner.tokens->items[i]);
    }

    Tokens_array_destroy(scanner.tokens);
}

bool scan_tokens() {
    while ( !is_at_end() ) {
        scanner.start = scanner.current;
        scan_token();
    }

    for ( int i = 0; i < scanner.tokens->num_items; i++ ) {
        char* temp = token_to_string(scanner.tokens->items[i]);
        printf("%s\n", temp);

        free(temp);
        temp = NULL;
    }

    add_TokenPtr_to_array(scanner.tokens, token_create(TOKEN_EOF, "\0", NULL, scanner.line));

    return scanner.had_error;
}

// Intended for passing ownership of the token array
// Caller must free the returned array of tokens
DynArray_Tokens* scanner_get_token_array() {
    DynArray_Tokens* temp = scanner.tokens;
    scanner.tokens = NULL;
    return temp;
}