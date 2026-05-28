#pragma once
#include "symbol_table.h"

// stops execution safely by deallocating memory, and throws an error message
void terminate_execution(int exit_cond, const char* error_format, ...);

//removes all commas from instruction
void remove_commas(char *string);

//ensures that a set of instructions are in the same mode, either 'w' or 'x'
int check_single_mode(int count, ...);

// returns the register value from your input, ensuring it is in range
int32_t get_valid_register(char* reg);
