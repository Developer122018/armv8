#include "../../assembler/lib/parser.h"
#include <stdio.h>
#include <string.h>

void madd_tests() {
    symbol_table  table;
    init_symbol_table(&table);

    char buffer[256];
    strcpy(buffer, "madd x0, x1, x2, x3");
    int32_t final_instr;
    final_instr = parse_instruction(buffer,&table,0);
    assert(final_instr == 0x9b020c20);

    strcpy(buffer, "madd xzr, x1, x2, x3");
    final_instr = parse_instruction(buffer,&table,0);
    assert(final_instr == 0x9b020c3f);

    strcpy(buffer, "madd w0, w1, wzr, w30");
    final_instr = parse_instruction(buffer,&table,0);
    assert(final_instr == 0x1b1f7820);

    deinit_symbol_table(&table);
}

void msub_tests() {
    symbol_table  table;
    init_symbol_table(&table);

    char buffer[256];
    strcpy(buffer, "msub x0, x1, x2, x3");
    int32_t final_instr;
    final_instr = parse_instruction(buffer,&table,0);
    assert(final_instr == 0x9b028c20);
    //printf("1.%0x\n", final_instr);

    strcpy(buffer, "msub xzr, x1, x2, x3");
    final_instr = parse_instruction(buffer,&table,0);
    assert(final_instr == 0x9b028c3f);
    //printf("2.%0x\n", final_instr);

    strcpy(buffer, "msub w0, w1, wzr, w30");
    final_instr = parse_instruction(buffer,&table,0);
    assert(final_instr == 0x1b1ff820);
    //printf("2.%0x\n", final_instr);

    deinit_symbol_table(&table);
}

void mul_tests() {
    symbol_table  table;
    init_symbol_table(&table);
    char buffer[256];
    int32_t mul_instr;
    int32_t madd_instr;

    //check they give same result
    strcpy(buffer, "mul x0, x1, x2");
    mul_instr = parse_instruction(buffer,&table,0);

    strcpy(buffer, "madd x0, x1, x2, xzr");
    madd_instr = parse_instruction(buffer,&table,0);
    assert(mul_instr == madd_instr);

    strcpy(buffer, "mul w0, w1, w2");
    mul_instr = parse_instruction(buffer,&table,0);

    strcpy(buffer, "madd w0, w1, w2, wzr");
    madd_instr = parse_instruction(buffer,&table,0);
    assert(mul_instr == madd_instr);

    deinit_symbol_table(&table);
}

void mneg_tests() {
    symbol_table  table;
    init_symbol_table(&table);
    char buffer[256];
    int32_t mneg_instr;
    int32_t msub_instr;

    //check they give same result
    strcpy(buffer, "mneg x0, x1, x2");
    mneg_instr = parse_instruction(buffer,&table,0);

    strcpy(buffer, "msub x0, x1, x2, xzr");
    msub_instr = parse_instruction(buffer,&table,0);
    assert(mneg_instr == msub_instr);

    strcpy(buffer, "mneg w0, w1, w2");
    mneg_instr = parse_instruction(buffer,&table,0);

    strcpy(buffer, "msub w0, w1, w2, wzr");
    msub_instr = parse_instruction(buffer,&table,0);
    assert(mneg_instr == msub_instr);

    deinit_symbol_table(&table);
}

void data_processing_tests() {
    madd_tests();
    msub_tests();
    mul_tests();
    mneg_tests();
}