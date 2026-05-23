#include "../lib/instruction.h"
#include "../lib/machine.h"
#include <stddef.h>
#include <stdint.h>

enum op_group get_group(int32_t instruction) {
    // Right shift 25 so bottom 4 bits are op group bits to match the mask.
    switch ((instruction >> 25) & OP_GROUP_MASK) {
        case 0b1000:
        case 0b1001:
            return DPI;
        case 0b0101:
        case 0b1101:
            return DPR;
        case 0b0100:
        case 0b0110:
        case 0b1100:
        case 0b1110:
            return LS;
        case 0b1010:
        case 0b1011:
            return BR;
        default:
            return INVALID;
    }
}

void process_data_imm(struct machine* emulator, int32_t instruction) {
    // size_t
    //     rd = instruction & RD_MASK,
    //     sf = (instruction & SF_MASK_DP) ? 64 : 32, // I don't know if this bit is useful, but we'll see.
    //     opc = instruction & OPC_MASK,
    //     opi = instruction & OPI_MASK;

    // if (rd == 0b11111 && !arithmetic_with_cond_flags) rd = ZR;
}

void process_data_reg(struct machine* emulator, int32_t instruction) {

}

void transfer_data(struct machine* emulator, int32_t instruction) {

}

void branch(struct machine* emulator, int32_t instruction) {

}
