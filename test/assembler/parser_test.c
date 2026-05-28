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

    // Add label and address to symbol table for testing
    add_entry(&table, "label", 0x6);

    // Create a buffer for the instruction "b label" and check it's parsed correctly
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%s", "b label");
    assert(parse_instruction(buffer, &table, 0x0) == 0x14000006);

    deinit_symbol_table(&table);
    printf("\nPassed test parse b instruction.\n");
}

// Run all tests
void parse_instr_tests(void) {
    parse_b_instr_test();
}
