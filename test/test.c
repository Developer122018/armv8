#include "./src/vector_test.c"
#include "./src/symbol_table_test.c"
#include "./src/parser_test.c"
#include <stdio.h>

int main() {
    printf("Starting emulator test suite...\n");

    // Add emulator tests here...

    printf("\nAll emulator tests passed!\n");

    printf("\nStarting assembler test suite...\n");

    vector_init_deinit_test();
    vector_push_test();

    symbol_table_init_deinit_test();
    symbol_table_hash_label_test();
    symbol_table_add_lookup_test();

    parse_int_test();

    // Add assembler tests here...

    printf("\nAll assembler tests passed!\n");

    return 0;
}
