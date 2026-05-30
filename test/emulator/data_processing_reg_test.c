#include "../../emulator/lib/instruction.h"
#include <assert.h>

uint32_t emulator_make_reg_mul_intr(uint32_t sf,uint32_t rm, uint32_t x, uint32_t ra, uint32_t rn, uint32_t rd) {
    uint32_t instr = rd;
    instr |= rn<<5;
    instr |= ra<<10;
    instr |= x<<15;
    instr |= rm<<16;
    instr |= 0b0011011000<<21;
    instr |= sf<<31;
    return instr;
}

uint32_t make_reg_bit_intr(uint32_t sf, uint32_t opc, uint32_t M, uint32_t opr, uint32_t rm, uint32_t operand, uint32_t rn, uint32_t rd) {
    uint32_t instr = rd;
    instr |= rn<<5;
    instr |= operand<<10;
    instr |= rm<<16;
    instr |= opr<<21;
    instr |= 0b101<<25;
    instr |= M<<28;
    instr |= opc<<29;
    instr |= sf<<31;
    return instr;
}

void test_reg_bit_logic() {
    struct machine m = init_machine();

    // Case 1: BIC instruction (rn & ~rm) - 32-bit mode
    // rm = 1, rn = 3, rd = 4
    m.registers[1] = 0x12345678;
    m.registers[3] = 3;

    // sf=0, opc=0, M=0, opr=0b0001 (BIC)
    uint32_t instr = make_reg_bit_intr(0, 0, 0, 0b0001, 1, 0, 3, 4);
    process_data_reg(&m, instr);

    // 0x12345678 inverted & 3 is 0xEDCBA987 & 3 = 3.
    // Explicitly verifying that the top 32 bits are zeroed out
    assert(m.registers[4] == 3);

    // Case 2: AND instruction with a Shift - 32-bit mode
    m.registers[1] = 0xFFFFFFFF0000000F; // 32-bit view is 0x0000000F
    m.registers[3] = 3;                     // 32-bit view is 0x00000003

    // sf=0, opc=0, M=0, opr=0b0000 (AND), operand=4 (shift by 4)
    // 0x0000000F LSL 4 = 0x000000F0.
    // 0x000000F0 & 0x00000003 = 0
    instr = make_reg_bit_intr(0, 0, 0, 0b0000, 1, 4, 3, 4);
    process_data_reg(&m, instr);
    assert(m.registers[4] == 0);
}

void test_reg_mul() {
    struct machine m = init_machine();
    m.registers[1] = 1;
    m.registers[2] = 2;
    m.registers[3] = 3;
    m.registers[4] = 4;
    // rm = 1, ra = 2, rn = 3, rd = 4

    // --- 32-bit Mode (sf = 0) ---
    // MADD: 2 + (3 * 1) = 5
    uint32_t instr = emulator_make_reg_mul_intr(0, 1, 0, 2, 3, 4);
    process_data_reg(&m, instr);
    assert(m.registers[4] == 5);

    // MSUB: 2 - (3 * 1) = -1
    // In 32-bit mode, -1 must zero-extend into the 64-bit register as 0x00000000FFFFFFFF
    instr = emulator_make_reg_mul_intr(0, 1, 1, 2, 3, 4);
    process_data_reg(&m, instr);
    assert(m.registers[4] == 0xFFFFFFFF);

    // --- 64-bit Mode (sf = 1) ---
    // MADD: 2 + (3 * 1) = 5
    instr = emulator_make_reg_mul_intr(1, 1, 0, 2, 3, 4);
    process_data_reg(&m, instr);
    assert(m.registers[4] == 5);

    // MSUB: 2 - (3 * 1) = -1
    // In 64-bit mode, -1 uses the entire width: 0xFFFFFFFFFFFFFFFF
    instr = emulator_make_reg_mul_intr(1, 1, 1, 2, 3, 4);
    process_data_reg(&m, instr);
    assert(m.registers[4] == 0xFFFFFFFFFFFFFFFF);

    terminate_machine(&m, stdout);
}

void data_processing_register_tests() {
    test_reg_mul();
    test_reg_bit_logic();
    printf("\nAll data processing tests passed!\n");
}
