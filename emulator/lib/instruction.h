#pragma once

#include "machine.h"
#include <stdint.h>

// Exception/system instructions ignored.
// #define OP_GROUP_MASK 0b0001111
#define RD_MASK 0b11111
#define SF_MASK_DP (1 << 31)
#define OPC_MASK (0b111 << 28)
#define OPI_MASK (0b111 << 23)

#define SF_MASK_DT (0b1 << 30)
#define U_MASK_DT (0b1 << 24)
#define L_MASK_DT (0b1 << 22)
#define RT_MASK_DT (0b11111)
#define BIT21_MASK (0b1 << 21)
#define I_MASK_DT (0b1 << 11)
#define imm12_MASK_DT 0x003FFC00
#define imm9_MASK_DT 0x001FF000

// Data transfer types (instruction bit 31)
#define DT_LOAD_LITERAL 0b0
#define DT_SINGLE_DATA_TRANSFER 0b1

// Branch types (instruction bits 31 and 30)
#define B_UNCONDITIONAL 0b00
#define B_REGISTER 0b11
#define B_CONDITIONAL 0b01

//Mask to isolate bits of registers
#define BOTTOM_32 (0b11111111111111111111111111111111)
#define MSB_OF_REG_64 (0b1ULL<<63)
#define MSB_OF_REG_32 (0b1<<31)

enum op_group {
    DPI, // Data Processing (Immediate)
    DPR, // Data Processing (Register)
    LS,  // Loads and Store
    BR,  // Branches
    INVALID,
};

// Returns the instruction group the argument is in.
enum op_group get_group(int32_t instruction);

//mask for instructions
enum mask_type {
    //
    OP_GROUP_MASK,

    // Data transfer:
    DT_TYPE,
    DT_simm19,

    // Branch:
    B_TYPE,
    B_simm26,
    B_XN,
    B_COND,
    B_simm19,
    //Data Processing Common
    DP_sf,
    DP_opc,

    // Data Processing(registers)
    DPR_rd,
    DPR_rn,
    DPR_rm,
    DPR_operand,
    DPR_opr,
    DPR_M,
        //multiplication type
    DPR_mul_x,
    DPR_mul_ra,
        // logic and arithmetic shifts
    DPR_shift,
    //Data Processing Immediate

};

// Extracts bits in range by shift right and mask
uint32_t mask(enum mask_type mask_type, int32_t instruction);

// Sign extend unsigned 32-bit integer to signed 64-bit integer
int64_t sign_ext(uint32_t num, int8_t num_bits);

// Handle Data Processing Immediate type instructions.
void process_data_imm(struct machine* emulator, int32_t instruction);

// Handle Data Processing Register type instructions.
void process_data_reg(struct machine* emulator, int32_t instruction);

// Handle Single Data Transfer type instructions.
void transfer_data(struct machine* emulator, int32_t instruction);

// Handle Branch type instructions.
void branch(struct machine* emulator, int32_t instruction);
