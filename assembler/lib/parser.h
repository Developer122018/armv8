#pragma once

#include "../lib/symbol_table.h"
#include <stdint.h>

// Given a null terminated integer string (in hex, decimal,
// octal, or binary) return the corresponding integer word.
int32_t parse_int(char* integer);
// Given a null terminated string containing an instruction and
// a symbol table, return the assembled instruction word.
int32_t parse_instruction(char* instruction, symbol_table* table);
