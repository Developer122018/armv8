#include "../../emulator/lib/instruction.h"
#include <assert.h>
#include <stdio.h>
#include "../../emulator/lib/instruction_helper.h"

// sign_ext tests:

void test_zero(void) {
    printf("\nStarting test zero...\n");

    for (int num_bits = 0; num_bits <= 32; num_bits++) {
        int64_t extended = sign_ext(0x0, num_bits);
        assert(extended == 0x0);
    }

    printf("Passed test zero.\n");
}

void test_num_bits_1(void) {
    printf("\nStarting test num bits 1...\n");

    int64_t extended = sign_ext(0x1, 1);
    assert(extended == 0xFFFFFFFFFFFFFFFF);

    printf("Passed test num bits 1.\n");
}

void test_num_bits_32(void) {
    printf("\nStarting test num bits 32...\n");

    // Sign bit 1
    int64_t extended = sign_ext(0x8A000000, 32);
    assert(extended == 0xFFFFFFFF8A000000);

    // Sign bit 0
    uint32_t to_extend = 0x0A000000;
    extended = sign_ext(to_extend, 32);
    assert(extended == to_extend);

    printf("Passed test num bits 32.\n");
}

// Check if bits above num_bits are discarded
void test_num_bits_less_than_num_length(void) {
    printf("\nStarting test num bits less than num length...\n");

    // Sign bit 1
    uint32_t to_extend = 0x4200;
    int64_t extended = sign_ext(to_extend, 10);
    assert(extended == 0xFFFFFFFFFFFFFE00);

    // Sign bit 0
    extended = sign_ext(to_extend, 11);
    assert(extended == 0x0000000000000200);

    printf("Passed test num bits less than num length.\n");
}

void test_adj_input_changes_sign_bit(void) {
    printf("\nStarting test adjacent input changes sign bit...\n");

    // Sign bit 0
    uint32_t to_extend = 0x7F;
    int64_t extended = sign_ext(to_extend, 8);
    assert(extended == to_extend);

    // Sign bit 1
    extended = sign_ext(to_extend + 1, 8);
    assert(extended == 0xFFFFFFFFFFFFFF80);

    printf("Passed test adjacent input changes sign bit.\n");
}

// mask tests:

void test_input_all_zeros(void) {
    printf("\nStarting test input all zeros...\n");

    for (enum mask_type type = 0; type <= B_simm19; type++) {
        assert(mask(type, 0x0) == 0x0);
    }

    printf("Passed test input all zeros.\n");
}

void test_input_all_ones(void) {
    printf("\nStarting test input all ones...\n");

    for (enum mask_type type = 0; type <= B_simm19; type++) {
        uint32_t x = mask(type, 0xFFFFFFFF);

        // Check that output is all ones regardless of length
        // If all bits of x are different to x + 1, a carry has gone through all bits, so they were all ones
        assert((x & (x + 1)) == 0);
    }

    printf("Passed test input all ones.\n");
}

void test_lsb_0(void) {
    printf("\nStarting test LSB = 0...\n");

    // LSB = 0 for mask type B_COND
    assert(mask(B_COND, 0x01234567) == 0x7);
    assert(mask(B_COND, 0xA9876543) == 0x3);

    printf("Passed test LSB = 0.\n");
}

void test_msb_31(void) {
    printf("\nStarting test MSB = 31...\n");

    // MSB = 31 for mask type B_TYPE
    assert(mask(B_TYPE, 0x7FFF0000) == 0x1);
    assert(mask(B_TYPE, 0x9FFF0000) == 0x2);

    printf("Passed test MSB = 31.\n");
}

void test_msb_equals_lsb(void) {
    printf("\nStarting test MSB = LSB...\n");

    // MSB = LSB = 31 for mask type DT_TYPE
    assert(mask(DT_TYPE, 0x7FFF0000) == 0x0);
    assert(mask(DT_TYPE, 0xCFFF0000) == 0x1);
    assert(mask(DT_TYPE, 0xAFFF0000) == 0x1);

    printf("Passed test MSB = LSB.\n");
}

void test_specific_mask(void) {
    printf("\nStarting test specific mask...\n");

    // Input = 00010100011110101100001001100011
    // Output = 0111101011000010011
    assert(mask(DT_simm19, 0x147AC263) == 0x3D613);

    printf("Passed test specific mask.\n");
}

void test_adjacent_bits_set(void) {
    printf("\nStarting test adjacent bits set to 1...\n");

    // Input = 110000011111
    assert(mask(B_XN, 0xC1F) == 0x0);

    printf("Passed test adjacent bits set to 1.\n");
}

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
    terminate_machine(&em,stdout);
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
    terminate_machine(&em,stdout);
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
    terminate_machine(&em,stdout);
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
    terminate_machine(&em,stdout);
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
    terminate_machine(&em,stdout);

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
    terminate_machine(&em,stdout);
}

// run all the tests
void test_instruction_helpers() {
    // sign_ext:
    test_zero();
    test_num_bits_1();
    test_num_bits_32();
    test_num_bits_less_than_num_length();
    test_adj_input_changes_sign_bit();

    // mask:
    test_input_all_zeros();
    test_input_all_ones();
    test_lsb_0();
    test_msb_31();
    test_msb_equals_lsb();
    test_specific_mask();
    test_adjacent_bits_set();

    //tests for data processing registers
    test_are_bits_set();
    test_check_reg_is_zero();
    test_shift_logical_not();
    test_shift_asr();
    test_shift_ror();
    test_shift_lsl();
    test_bics_flags();
    test_substraction_with_flags();
}