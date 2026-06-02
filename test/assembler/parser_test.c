#include "../../assembler/lib/parser.h"
#include <assert.h>

void parse_int_test(void) {
    printf("\nStarting parse int test...\n");

    assert(parse_int("12251") == 12251);
    assert(parse_int("-231") == -231);
    assert(parse_int("0xaB") == 171);
    assert(parse_int("-0x123") == -291);

    printf("Finished parse int test...\n");
}

// Branch instruction tests:

void parse_b_instr_test(void) {
    printf("\nStarting test parse b instruction...\n");
    symbol_table table;
    init_symbol_table(&table);

    // FIX: Change address to a 4-byte aligned boundary (0x8)
    add_entry(&table, "label", 0x8);

    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%s", "b label");

    // FIX: Expected encoding for word offset 2 is 0x14000002
    assert(parse_instruction(buffer, &table, 0x0) == 0x14000002);

    deinit_symbol_table(&table);
    printf("\nPassed test parse b instruction.\n");
}

void parse_b_cond_instr_test(void) {
    printf("\nStarting test parse b.cond instruction...\n");
    symbol_table table;
    init_symbol_table(&table);

    // FIX: Change address to a 4-byte aligned boundary (0x8)
    add_entry(&table, "label", 0x8);

    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%s", "b.ge label");

    // FIX: Expected encoding for word offset 2 with 'ge' condition is 0x5400004A
    assert(parse_instruction(buffer, &table, 0x0) == 0x5400004A);

    deinit_symbol_table(&table);
    printf("\nPassed test parse b.cond instruction.\n");
}

void parse_br_instr_test(void) {
    printf("\nStarting test parse br instruction...\n");
    symbol_table table;
    init_symbol_table(&table);

    // Create a buffer for the instruction "br x5" and check it's parsed correctly
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%s", "br x5");
    assert(parse_instruction(buffer, &table, 0x0) == 0xD61F00A0);

    deinit_symbol_table(&table);
    printf("\nPassed test parse br instruction.\n");
}

// Run all tests
void parse_instr_tests(void) {
    parse_b_instr_test();
    parse_b_cond_instr_test();
    parse_br_instr_test();
}
