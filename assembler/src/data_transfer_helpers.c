#include "../lib/data_transfer_helpers.h"
#include "../../emulator/lib/instruction.h"

// These function make the appropriate instruction given the key parts

// Make a load literal instruction
uint32_t mk_load_literal(int sf, int32_t simm19, int rt) {
    uint32_t instr = DT_LOAD_LITERAL << 31;
    if (sf) instr |= (1u << 30);
    instr |= (0b011 << 27);
    instr |= ((simm19 & 0x7FFFF) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Make the base of a single data transfer instruction
uint32_t sdt_base(int sf, int U, int L) {
    uint32_t instr = DT_SINGLE_DATA_TRANSFER << 31;
    if (sf) instr |= (1u << 30);
    instr |= (1u << 29) | (1u << 28) | (1u << 27);
    if (U) instr |= (0b1 << 24); // U MASK
    if (L) instr |= (0b1 << 22); // L MASK
    return instr;
}

// Make an unsigned immediate offset sdt instruction
uint32_t mk_sdt_unsigned(int sf, int L, uint32_t imm12, int xn, int rt) {
    uint32_t instr = sdt_base(sf, 1, L);
    instr |= ((imm12 & 0xFFF) << 10);
    instr |= ((xn & 0x1F) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Make a register offset sdt instruction
uint32_t mk_sdt_reg_offset(int sf, int L, int xm, int xn, int rt) {
    uint32_t instr = sdt_base(sf, 0, L);
    instr |= (0b1 << 21); // BIT 21 MASK
    instr |= ((xm & 0x1F) << 16);
    instr |= (1u << 14) | (1u << 13)|(1u << 11);
    instr |= ((xn & 0x1F) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Make a pre/post indexed sdt instruction
uint32_t mk_sdt_prepost(int sf, int L, int32_t simm9, int I, int xn, int rt) {
    uint32_t instr = sdt_base(sf, 0, L);
    instr |= (((uint32_t)(simm9 & 0x1FF)) << 12);
    if (I) instr |= (0b1 << 11); // I MASK
    instr |= (1u << 10);
    instr |= ((xn & 0x1F) << 5);
    instr |= (rt & 0x1F);
    return instr;
}
