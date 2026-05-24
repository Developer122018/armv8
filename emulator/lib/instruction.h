#pragma once

#include "machine.h"
#include <stdint.h>

// Exception/system instructions ignored.
#define OP_GROUP_MASK 0b0001111
#define RD_MASK 0b11111
#define SF_MASK_DP (1 << 31)
#define OPC_MASK (0b111 << 28)
#define OPI_MASK (0b111 << 23)

#define SF_MASK_DT (0b1 << 30)
#define DT_TYPE_MASK (0b1 << 31)
#define U_MASK_DT (0b1 << 24)
#define L_MASK_DT (0b1 << 22)
#define RT_MASK_DT (0b11111)
#define simm19_MASK_DT 0x7FFFF
#define SINGLE_DATA_TRANSFER 0x80000000 // Only 31st bit is 1
#define LOAD_LITERAL 0x00000000
#define BIT21_MASK (0b1 << 21)
#define I_MASK_DT (0b1 << 11)
#define imm12_MASK_DT 0x003FFC00
#define imm9_MASK_DT 0x001FF000

enum op_group {
    DPI, // Data Processing (Immediate)
    DPR, // Data Processing (Register)
    LS,  // Loads and Store
    BR,  // Branches
    INVALID,
};

// Returns the instruction group the argument is in.
enum op_group get_group(int32_t instruction);

// Handle Data Processing Immediate type instructions.
void process_data_imm(struct machine* emulator, int32_t instruction);

// Handle Data Processing Register type instructions.
void process_data_reg(struct machine* emulator, int32_t instruction);

// Handle Single Data Transfer type instructions.
void transfer_data(struct machine* emulator, int32_t instruction);

// Handle Branch type instructions.
void branch(struct machine* emulator, int32_t instruction);
