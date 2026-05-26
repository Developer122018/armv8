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

    terminate_machine(&m, stdout);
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

    terminate_machine(&m, stdout);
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

    terminate_machine(&m, stdout);
    printf("Passed test register branch ignores XZR.\n");
}

void test_conditional_true(void) {
    printf("\nStarting test conditional branch true...\n");
    struct machine m = init_machine();
    int64_t pc_value = 0x400000;
    uint32_t simm19 = 0x1;
    int64_t expected_pc_value = 0x400004;

    // EQ (Z == 1)
    m.registers[PC] = pc_value;
    m.pstate[ZERO] = 1;
    branch(&m, make_conditional_instr(simm19, 0b0000));
    assert(m.registers[PC] == expected_pc_value);

    // NE (Z == 0)
    m.registers[PC] = pc_value;
    m.pstate[ZERO] = 0;
    branch(&m, make_conditional_instr(simm19, 0b0001));
    assert(m.registers[PC] == expected_pc_value);

    // GE (N == V)
    m.registers[PC] = pc_value;
    m.pstate[NEGATIVE] = 1;
    m.pstate[OVERFLOW] = 1;
    branch(&m, make_conditional_instr(simm19, 0b1010));
    assert(m.registers[PC] == expected_pc_value);

    // GT (Z == 0 && N == V) using GE pstate
    m.registers[PC] = pc_value;
    m.pstate[ZERO] = 0;
    branch(&m, make_conditional_instr(simm19, 0b1100));
    assert(m.registers[PC] == expected_pc_value);

    // LT (N != V)
    m.registers[PC] = pc_value;
    m.pstate[NEGATIVE] = 0;
    m.pstate[OVERFLOW] = 1;
    branch(&m, make_conditional_instr(simm19, 0b1011));
    assert(m.registers[PC] == expected_pc_value);

    // LE (!(Z == 0 && N == V)) using LT pstate
    m.registers[PC] = pc_value;
    branch(&m, make_conditional_instr(simm19, 0b1101));
    assert(m.registers[PC] == expected_pc_value);

    // AL (any)
    m.registers[PC] = pc_value;
    branch(&m, make_conditional_instr(simm19, 0b1110));
    assert(m.registers[PC] == expected_pc_value);

    terminate_machine(&m, stdout);
    printf("Passed test conditional branch true.\n");
}

void test_conditional_false(void) {
    printf("\nStarting test conditional branch false...\n");
    struct machine m = init_machine();
    int64_t pc_value = 0x400000;
    uint32_t simm19 = 0x1;

    // EQ (Z == 1)
    m.registers[PC] = pc_value;
    m.pstate[ZERO] = 0;
    branch(&m, make_conditional_instr(simm19, 0b0000));
    assert(m.registers[PC] == pc_value);

    // GE (N == V)
    m.registers[PC] = pc_value;
    m.pstate[NEGATIVE] = 0;
    m.pstate[OVERFLOW] = 1;
    branch(&m, make_conditional_instr(simm19, 0b1010));
    assert(m.registers[PC] == pc_value);

    // GT (Z == 0 && N == V)
    m.registers[PC] = pc_value;
    branch(&m, make_conditional_instr(simm19, 0b1100));
    assert(m.registers[PC] == pc_value);

    terminate_machine(&m, stdout);
    printf("Passed test conditional branch false.\n");
}

void test_conditional_simm19_sign(void) {
    printf("\nStarting test conditional branch simm19 sign...\n");
    struct machine m = init_machine();
    int64_t pc_value = 0x400000;
    uint8_t al_cond = 0b1110; // Tested using AL (always branch)

    // Positive simm19
    m.registers[PC] = pc_value;
    branch(&m, make_conditional_instr(0xA, al_cond)); // 10
    assert(m.registers[PC] == 0x400028); // pc_value + 40

    // Negative simm19
    m.registers[PC] = pc_value;
    branch(&m, make_conditional_instr(0x3FFFFF6, al_cond)); // -10
    assert(m.registers[PC] == 0x3FFFD8); // pc_value - 40

    // Zero simm19
    m.registers[PC] = pc_value;
    branch(&m, make_conditional_instr(0x0, al_cond));
    assert(m.registers[PC] == pc_value);

    terminate_machine(&m, stdout);
    printf("Passed test conditional branch simm19 sign.\n");
}

// Branch doesn't update registers (except PC) or pstate
void test_branch_preserves_other_registers() {
    printf("\nStarting test branch preserves other registers...\n");
    struct machine m = init_machine();
    int64_t register_value = 0x810;

    for (int i = 0; i < REGISTER_COUNT; i++) {
        m.registers[i] = register_value;
    }
    for (int i = 0; i <= OVERFLOW; i++) {
        m.pstate[i] = 1;
    }
    m.registers[PC] = 0x400000;

    branch(&m, make_unconditional_instr(0xA));
    branch(&m, make_register_instr(0xA));
    branch(&m, make_conditional_instr(0xA, 0b1110));

    for (int i = 0; i < REGISTER_COUNT; i++) {
        if (i != PC) {
            assert(m.registers[i] == register_value);
        }
    }
    for (int i = 0; i <= OVERFLOW; i++) {
        assert(m.pstate[i] == 1);
    }

    terminate_machine(&m, stdout);
    printf("Passed test branch preserves other registers.\n");
}

// run all the tests
void test_branch(void) {
    test_unconditional();
    test_register();
    test_register_ignores_xzr();
    test_conditional_true();
    test_conditional_false();
    test_conditional_simm19_sign();
    test_branch_preserves_other_registers();
}