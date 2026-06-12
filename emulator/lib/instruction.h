/*
 * Functions to execute an instruction on a given emulator
 * and extract the components of the instruction.
 */

#pragma once

#include "machine.h"
#include <stdint.h>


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

enum mask_type {
    OP_GROUP_MASK,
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
    DT_SF,
    DT_RT,
    DT_U,
    DT_L,
    DT_Bit21,
    DT_I,
    DT_XM,
    DT_simm9,
    DT_imm12,
    DT_XN,
    // Branch:
    B_TYPE,
    B_simm26,
    B_XN,
    B_COND,
    B_simm19, // Pls keep this last for looping through values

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
