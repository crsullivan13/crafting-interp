#include <stdio.h>
#include <stdlib.h>

#include  "interp.h"

int main(int argc, char** argv) {

    if ( argc > 2 ) {
        printf("USAGE: lox-interp [script/blank]\n");
        exit(64); // sysexits.h
    } else if ( argc == 2 ) {
        interp_run_file(argv[1]);
    } else {
        interp_run_prompt();
    }

}