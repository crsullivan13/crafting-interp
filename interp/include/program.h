#ifndef PROGRAM_H
#define PROGRAM_H

#include <stdbool.h>
#include <stdint.h>

#include "dynamic_array.h"

DEFINE_DYNARRAY(Program, char);

DynArray_Program* program_create(uint64_t starting_size);
void program_destroy(DynArray_Program* prog);
void program_read_from_file(DynArray_Program* prog, char* file_name);
int program_read_from_stdin(DynArray_Program* prog);
void program_overwrite(DynArray_Program* prog);

#endif