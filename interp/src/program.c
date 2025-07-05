#include <stdio.h>
#include <stdlib.h>

#include "program.h"

IMPL_DYNARRAY(Program, char);

DynArray_Program* program_create(uint64_t starting_size) {
    return Program_array_create(starting_size);
}

void program_destroy(DynArray_Program* prog){
    Program_array_destroy(prog);
}

void program_read_from_file(DynArray_Program* prog, char* file_name) {
    FILE *fp;

    fp = fopen(file_name, "r");
    if ( fp == NULL ) {
        perror("run_file: failed to open file");
        exit(66);
    }

    int byte;
    while ( ( byte = getc(fp) ) != EOF ) {
        add_char_to_array(prog, (char)byte);
    }
    add_char_to_array(prog, '\0');

    fclose(fp);
}

int program_read_from_stdin(DynArray_Program* prog) {
    int byte;
    while ( ( byte = getchar() ) != '\n' && byte != EOF )
    {
        add_char_to_array(prog, (char)byte);
    }
    add_char_to_array(prog, '\0');

    return byte;
}

void program_overwrite(DynArray_Program* prog) {
    prog->num_items = 0;
}