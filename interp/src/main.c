#include <stdio.h>
#include <stdlib.h>

#include  "interp.h"
#include "expr.h"
#include "ast_printer.h"

int main(int argc, char** argv) {

    if ( argc > 2 ) {
        printf("USAGE: lox-interp [script/blank]\n");
        exit(64); // sysexits.h
    } else if ( argc == 2 ) {
        interp_run_file(argv[1]);
    } else {
        // print(create_binary_expr(create_unary_expr(token_create(MINUS, "-", NULL, 1), create_literal_expr(token_create(NUMBER, "123", "123", 1))), 
        //                         token_create(PLUS, "+", NULL, 1), 
        //                         create_literal_expr(token_create(NUMBER, "123", "123", 1))));
        interp_run_prompt();
    }

}