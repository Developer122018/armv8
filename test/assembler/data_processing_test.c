#include "../../assembler/lib/parser.h"
#include <stdio.h>
#include <string.h>

void madd_test() {
    printf("before char*\n");
    symbol_table  table;
    init_symbol_table(&table);
    char buffer[256];
    strcpy(buffer, "madd x0, x1, x2, x3");
    int32_t final_instr = parse_instruction(buffer,&table);
    deinit_symbol_table(&table);
    assert(final_instr == 0x9b020c20);
}

void data_processing_tests() {
    madd_test();
}