#include "../../emulator/lib/instruction.h"
#include <assert.h>
#include <stdio.h>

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
    assert(extended == 0xFFFFFFFFFA000000);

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

    printf("Passed test num bits num bits less than num length.\n");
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

// Input all zeros (check x == 0)
// Input all ones (check (x & (x + 1)) == 0)
// Lsb = 0 (b cond)
// Msb = 32 (b type)
// Lsb = Msb (dt type)
// Specific mask (dt simm19)
// Adjacent bits set to 1 (b xn, input 0xC1F)

// run all the tests
void test_instruction_helpers() {
    test_zero();
    test_num_bits_1();
    test_num_bits_32();
    test_num_bits_less_than_num_length();
    test_adj_input_changes_sign_bit();
}