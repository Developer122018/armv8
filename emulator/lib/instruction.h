#pragma once

#include "machine.h"
#include <stdint.h>

// Exception/system instructions ignored.
#define OP_GROUP_MASK 0b0001111
#define RD_MASK 0b11111
#define SF_MASK_DP (1 << 31)
#define OPC_MASK (0b111 << 28)
#define OPI_MASK (0b111 << 23)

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
