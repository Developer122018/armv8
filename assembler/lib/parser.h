#pragma once

#include "../lib/symbol_table.h"
#include "../lib/data_transfer_helpers.h"
#include "../lib/parser_helpers.h"
#include <stdint.h>

#define equals(s1, s2) strcmp(s1, s2) == 0

// For each instruction type: given a space separated string of
// operands and a symbol table, return the assembled instruction word.

// madd, msub
int32_t make_reg_mul_intr(uint32_t x, char* operands);

int32_t get_shift(char* shift);

// Data processing (register) - called by others below
int32_t make_data_processing_reg_instr(uint32_t opc, uint32_t N, uint32_t M, uint32_t bit_24,
                                        char* operands, char* rd_r, char* rn_r, char* rm_r);

// Data processing (immediate) - called by others below
int32_t make_data_processing_imm_instr(uint32_t opc, uint32_t opi, char* operands, char* rd_r, char* rn_r, char* imm);

// movn, movz, movk
int32_t make_wide_move_instr(uint8_t opc, char* operands);

// add, adds, sub, subs
int32_t make_data_processing_arithmetic_instr(uint32_t opc, char* operands);

// and, bic, orr, orn, eor, eon, ands, bics
int32_t make_reg_bit_logic_instr(uint32_t opc, uint32_t N, char* operands);

// Unconditional branch
int32_t make_b_instr(char* operands, symbol_table* table,uint32_t pc);

// Conditional branch
int32_t make_b_cond_instr(char* opcode, char* operands, symbol_table* table, uint32_t pc);

// Register branch
int32_t make_br_instr(char* operands);

// Store
int32_t make_store(int L, int sf, int rt, char* operands);

// Load
int32_t make_load(int sf, int rt, char* operands, symbol_table* table, uint32_t pc);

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
