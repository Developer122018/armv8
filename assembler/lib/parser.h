#pragma once

#include "../lib/symbol_table.h"
#include <stdint.h>

#define equals(s1, s2) strcmp(s1, s2) == 0

// Given a null terminated integer string (in hex or decimal
// only!) return the corresponding integer word. Don't put
// leading 0s for a decimal value! (or else it will be interpreted
// as an octal).
int32_t parse_int(char* integer);

// Given a null terminated string containing an instruction and
// a symbol table, return the assembled instruction word.
int32_t parse_instruction(char* instruction, symbol_table* table);
