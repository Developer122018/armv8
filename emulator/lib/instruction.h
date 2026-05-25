#pragma once

#include "machine.h"
#include <stdint.h>

// Remove the one below of Girisha pushes her code.
#define OP_GROUP_MASK 0b0001111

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

enum op_group {
    DPI, // Data Processing (Immediate)
    DPR, // Data Processing (Register)
    LS,  // Loads and Store
    BR,  // Branches
    INVALID,
};

// Returns the instruction group the argument is in.
enum op_group get_group(int32_t instruction);

enum mask {
    // Data processing immediate:
    DPI_RD,
    DPI_SF,
    DPI_OPC,
    DPI_OPI,
    DPI_SH,
    DPI_IMM12,
    DPI_RN,
    DPI_HW,
    DPI_IMM16,

    // Data transfer:
    DT_TYPE,
    DT_simm19,

    // Branch:
    B_TYPE,
    B_simm26,
    B_XN,
    B_COND,
    B_simm19, // Pls keep this last for looping through values
};

// Extracts bits in range by shift right and mask
uint32_t mask(enum mask mask_type, int32_t instruction);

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
