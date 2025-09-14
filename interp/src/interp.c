#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "ast_printer.h"
#include "program.h"
#include "scanner.h"
#include "parser.h"

#define DEFAULT_PROG_ARRAY_SIZE 100

static bool had_error = false;

static void run(char* bytes, uint64_t size) {
    // Add scanner code here when have it
    scanner_init(size, bytes);
    had_error = scan_tokens();
    parser_init(scanner_get_token_array()); // TO PONDER: is this really the best way to do this?
    Expr* expr = parse();
    print(expr);
    free_expr(expr);
    // for ( int i = 0; i < size; i++ ) {
    //     printf("%c", bytes[i]);
    // }
    // printf("\n");

    scanner_destroy();
    parser_destroy();
}

void interp_run_file(char* file) {

    DynArray_Program* prog = program_create(DEFAULT_PROG_ARRAY_SIZE);
    program_read_from_file(prog, file);

    // minus one on items to ignore the null terminator
    run(prog->items, prog->num_items - 1);

    program_destroy(prog);

    if ( had_error ) {
        exit(65);
    }
}

void interp_run_prompt() {

    DynArray_Program* prog = program_create(DEFAULT_PROG_ARRAY_SIZE);

    int byte;
    do {
        program_overwrite(prog);
        printf("> ");
        byte = program_read_from_stdin(prog);
        // minus one on items to ignore the null terminator
        run(prog->items, prog->num_items - 1);
        had_error = false;
    } while( prog->items != NULL && byte != EOF );

    program_destroy(prog);
}