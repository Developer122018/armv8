/*
 * Functions to parse and format lines of assembly into their tokens.
 */

#pragma once

#include "symbol_table.h"

// Given a null terminated integer string (in hex or decimal
// only!) return the corresponding integer word. Don't put
// leading 0s for a decimal value! (or else it will be interpreted
// as an octal).
int32_t parse_int(char* integer);

// Creates a mask between bits 0 and width inclusive
uint32_t mask_to_width(uint8_t width);

// stops execution safely by deallocating memory, and throws an error message
void terminate_execution(int exit_cond, const char* error_format, ...);

//removes all commas from instruction
void remove_spaces(char **operands);

//ensures that a set of instructions are in the same mode, either 'w' or 'x'
int check_single_mode(int count, ...);

// returns the register value from your input, ensuring it is in range
int32_t get_valid_register(char* reg);
