#include "../../emulator/lib/instruction.h"
#include <assert.h>
#include "../../emulator/lib/instruction_helper.h"

void test_are_bits_set() {
    uint32_t instr = 0b01011;
    assert(are_bits_set(instr,2,0,1) == 1);
    assert(are_bits_set(instr,3,0,1,3) == 1);
    assert(are_bits_set(instr,1,2) == 0);
    assert(are_bits_set(instr,3,0,2,3) == 0);
    assert(are_bits_set(instr,1,35) == -1);
}

void test_check_reg_is_zero() {
    assert(check_reg_is_zero(0) == 0);
    assert(check_reg_is_zero(15) == 15);
    assert(check_reg_is_zero(31) == ZR);
}

void test_shift_logical_not() {
    struct machine em = init_machine();
    em.registers[1] = 0x12345678ULL; // rm = 1
    int32_t opr = 0b0001;
    // no shift 32
    uint64_t result = shift(&em, opr, 0, 32, 1);
    assert(result == 0xEDCBA987ULL);
    // no shift 64
    result = shift(&em, opr, 0, 64, 1);
    assert(result == 0xFFFFFFFFEDCBA987ULL);
    terminate_machine(&em);
}

void test_shift_asr() {
    struct machine em = init_machine();
    //32 bits
    em.registers[1] = 0x80000000ULL; // rm = 1
    int32_t opr = 0b1100;
    uint64_t result = shift(&em, opr, 4, 32, 1);
    assert(result == 0xF8000000ULL);
    assert((result >> 32) == 0);

    //64 bits
    em.registers[1] = 0x8000000000000000ULL;
    result = shift(&em, opr, 8, 64, 1);
    assert(result == 0xFF80000000000000ULL);
    terminate_machine(&em);
}

void test_shift_ror() {
    struct machine em = init_machine();
    //32 bit
    em.registers[1] = 0x80000000ULL; // rm = 1
    int32_t opr = 0b0110;
    uint64_t result1 = shift(&em, opr, 4, 64, 1);
    assert(result1 == 0x08000000ULL);

    em.registers[1] = 0x000000000000000FLL; // rm = 1
    uint64_t result2 = shift(&em, opr, 4, 64, 1);
    assert(result2 == 0xF000000000000000ULL);

    // 64 bit
    em.registers[1] = 0x80000000ULL;
    uint64_t result1_64 = shift(&em, opr, 4, 64, 1);
    assert(result1_64 == 0x0000000008000000ULL);

    em.registers[1] = 0xF00000000000000FLL;
    uint64_t result2_64 = shift(&em, opr, 4, 64, 1);
    assert(result2_64 == 0xFF00000000000000ULL);
    terminate_machine(&em);
}

void test_shift_lsl() {
    struct machine em = init_machine();

    // 32 bits
    em.registers[1] = 0xFFFFFFFF0000000FULL;
    int32_t opr = 0b0000;
    uint64_t out = shift(&em, opr, 4, 32, 1);
    assert(out == 0x000000F0ULL);

    em.registers[1] = 0xFFFFFFFFULL;
    out = shift(&em, opr, 4, 32, 1);
    assert(out == 0xFFFFFFF0ULL);

    // 64 bits
    em.registers[1] = 0xFFFFFFFF0000000FULL;
    out = shift(&em, opr, 4, 64, 1);
    assert(out == 0xFFFFFFF0000000F0ULL);

    em.registers[1] = 0xFFFFFFFFULL;
    out = shift(&em, opr, 4, 64, 1);
    assert(out == 0x0000000FFFFFFFF0ULL);
    terminate_machine(&em);
}

void test_bics_flags() {
    struct machine em = init_machine();
    em.registers[1] = 0x0000000055555555ULL; // Rn
    em.registers[2] = 0x0000000055555555ULL; // Rm
    int32_t opr = 0b0001;
    register_bit_logic(&em, 2, 1, ZR, 0b11, opr, 0, 32);

    assert(em.pstate[ZERO] == 1);
    assert(em.pstate[NEGATIVE] == 0);
    assert(em.registers[ZR] == 0 && "ZR should never change");
    terminate_machine(&em);

}

void test_substraction_with_flags() {
    struct machine em = init_machine();
    em.registers[1] = 0x0000000000000001ULL; // rn = 1
    em.registers[2] = 0x0000000000000002ULL; // rm = 2

    int32_t opr = 0b1000;
    register_arithmetic(&em, 2, 1, 3, 0b11, opr, 0, 32);
    assert(em.registers[3] == 0xFFFFFFFFULL);
    assert(em.pstate[ZERO] == 0);
    assert(em.pstate[NEGATIVE] == 1 && "Should be negative");
    terminate_machine(&em);
}

void helper_tests() {
    test_are_bits_set();
    test_check_reg_is_zero();
    test_shift_logical_not();
    test_shift_asr();
    test_shift_ror();
    test_shift_lsl();
    test_bics_flags();
    test_substraction_with_flags();
    printf("instruction helper tests passed\n");
}
