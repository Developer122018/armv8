#pragma once

#include "../lib/symbol_table.h"
#include "../lib/data_transfer_helpers.h"
#include "../lib/parser_helpers.h"
#include <stdint.h>

#define equals(s1, s2) strcmp(s1, s2) == 0

// Given a null terminated integer string (in hex or decimal
// only!) return the corresponding integer word. Don't put
// leading 0s for a decimal value! (or else it will be interpreted
// as an octal).
int32_t parse_int(char* integer);

// Creates a mask between bits 0 and width inclusive
uint32_t mask_to_width(uint8_t width);

// For each instruction type: given a space separated string of
// operands and a symbol table, return the assembled instruction word.

// Unconditional branch
int32_t make_b_instr(char* operands, symbol_table* table);

// Conditional branch
int32_t make_b_cond_instr(char* opcode, char* operands, symbol_table* table);

// Register branch
int32_t make_br_instr(char* operands);

// Alias helpers - insert rzr into suitable places in operands:

// Insert rzr at the start of operands, for cmp, cmn and tst
void make_compare_alias_operands(char** operands_ptr);

// Insert rzr after rd, for neg(s), mvn and mov
void make_move_alias_operands(char** operands_ptr);

// Insert rzr at the end of operands, for mul and mneg
void make_multiply_alias_operands(char** operands_ptr);

// Given a null terminated string containing an instruction and
// a symbol table, return the assembled instruction word.
int32_t parse_instruction(char* instruction, symbol_table* table, uint32_t pc);

int32_t make_reg_mul_intr(uint32_t x, char* operands);
