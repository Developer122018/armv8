#include "./assembler/vector_test.c"
#include "./assembler/symbol_table_test.c"
#include "./assembler/parser_test.c"
#include "./emulator/instruction_helper_test.c"
#include "./emulator/transfer_data_test.c"
#include "./emulator/branch_test.c"
#include "./assembler/data_processing_test.c"
#include "./assembler/data_transfer_tests.c"
#include "./emulator/data_processing_reg_test.c"
#include <stdio.h>


int main() {
    printf("Starting emulator test suite...\n");

    test_instruction_helpers();
    test_transfer_data();
    test_branch();
    data_processing_register_tests();

    printf("\nAll emulator tests passed!\n");

    printf("\nStarting assembler test suite...\n");
    vector_init_deinit_test();
    vector_push_test();

    symbol_table_init_deinit_test();
    symbol_table_hash_label_test();
    symbol_table_add_lookup_test();

    parse_int_test();
    data_processing_tests();
    parse_instr_tests();

    // Add assembler tests here...
    data_transfer_tests();

    printf("\nAll assembler tests passed!\n");

    return 0;
}
