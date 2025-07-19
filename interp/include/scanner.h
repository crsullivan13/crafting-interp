#ifndef SCANNER_H
#define SCANNER_H

#include <stdbool.h>
#include <stdint.h>

#include "tokens.h"

void scanner_init(uint64_t source_size, const char* source);
void scanner_destroy();
bool scan_tokens();

DynArray_Tokens* scanner_get_token_array();

#endif