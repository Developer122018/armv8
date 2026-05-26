#include "../../emulator/lib/instruction.h"
#include <assert.h>
#include <stdio.h>

// Helpers:

int32_t make_unconditional_instr(uint32_t simm26) {
    return (0b101 << 26) | simm26;
}

int32_t make_register_instr(uint32_t xn) {
    return (0xD61F << 16) | (xn << 5);
}

int32_t make_conditional_instr(uint32_t simm19, uint32_t cond) {
    return (0b10101 << 26) | (simm19 << 5) | cond;
}

// Branch tests:

void test_unconditional(void) {
    printf("\nStarting test unconditional branch...\n");
    struct machine m = init_machine();
    int64_t pc_value = 0x400000;

    // Positive simm26
    m.registers[PC] = pc_value;
    branch(&m, make_unconditional_instr(0xA)); // 10
    assert(m.registers[PC] == 0x400028); // pc_value + 40

    // Negative simm26
    m.registers[PC] = pc_value;
    branch(&m, make_unconditional_instr(0x3FFFFF6)); // -10
    assert(m.registers[PC] == 0x3FFFD8); // pc_value - 40

    // Zero simm26
    m.registers[PC] = pc_value;
    branch(&m, make_unconditional_instr(0x0));
    assert(m.registers[PC] == pc_value);

    terminate_machine(&m);
    printf("Passed test unconditional branch.\n");
}

void test_register(void) {
    printf("\nStarting test register branch...\n");
    struct machine m = init_machine();
    uint8_t xn = 10;

    // Check register branch is independent of pc value
    for (int64_t pc_value = 0x0; pc_value < 0x100; pc_value += 0x10) {
        m.registers[PC] = pc_value;
        branch(&m, make_register_instr(xn));
        assert(m.registers[PC] == m.registers[xn]);
    }

    terminate_machine(&m);
    printf("Passed test register branch.\n");
}

void test_register_ignores_xzr(void) {
    printf("\nStarting test register branch ignores XZR...\n");
    struct machine m = init_machine();

    // Branch should not change PC value
    for (int64_t pc_value = 0x0; pc_value < 0x100; pc_value += 0x10) {
        m.registers[PC] = pc_value;
        branch(&m, make_register_instr(ZR));
        assert(m.registers[PC] == pc_value);
    }

    terminate_machine(&m);
    printf("Passed test register branch ignores XZR.\n");
}

void test_conditional_true(void) {
    printf("\nStarting test conditional branch true...\n");
    struct machine m = init_machine();



    terminate_machine(&m);
    printf("Passed test conditional branch true.\n");
}

// conditional true
// conditional false (eq, ge, gt)
// conditional simm19 sign
// branch doesnt update registers

// run all the tests
void test_branch(void) {
    test_unconditional();
    test_register();
    test_register_ignores_xzr();
}