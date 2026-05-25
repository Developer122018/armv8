#pragma once

#include "instruction.h"
#include <stdint.h>

//currently only includes helpers used in DP Registers
uint32_t check_reg_is_zero(uint32_t reg);
uint64_t shift(const struct machine* emulator,
                int32_t opr,  uint32_t shift_value,
                uint32_t sf,  uint32_t rm);
int are_bits_set(uint32_t instruction, size_t n,...);
enum op_group get_group( int32_t instruction);
uint32_t mask( enum mask_type mask_type, int32_t instruction);
void set_flags(struct machine* emulator, int64_t last_value,  uint32_t sf);
uint32_t check_reg_is_zero(uint32_t reg);
void register_mul(struct machine* emulator,
                             int32_t operand,
                             uint32_t rd,
                             uint32_t rn,
                             uint32_t rm);
uint64_t shift(const struct machine* emulator,
                int32_t opr,  uint32_t shift_value,
                uint32_t sf,  uint32_t rm);
void register_bit_logic(struct machine* emulator,  uint32_t rm,  uint32_t rn,  uint32_t rd,
                         uint32_t opc,  int32_t opr,  uint32_t operand,  uint32_t sf);
void register_arithmetic(struct machine* emulator,  uint32_t rm,  uint32_t rn,  uint32_t rd,
                         uint32_t opc,  int32_t opr,  uint32_t operand,  uint32_t sf);





