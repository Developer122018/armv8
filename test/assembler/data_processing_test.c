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

void and_tests() {
    symbol_table table;
    init_symbol_table(&table);
    char buffer[256];
    strcpy(buffer, "and w0, w1, w2");
    //printf("%0x",parse_instruction(buffer,&table,0));

    strcpy(buffer, "and w0, w1, w2, lsl, #10");
    //printf("%0x",parse_instruction(buffer,&table,0));

    deinit_symbol_table(&table);
}

void add_tests() {
    symbol_table table;
    init_symbol_table(&table);
    char buffer[256];

    strcpy(buffer, "add w0, w1, #15");
    assert(0x11003C20 == parse_instruction(buffer,&table,0));

    strcpy(buffer, "add x5, x6, #2, lsl #12");
    assert(0x914008C5 == parse_instruction(buffer,&table,0));

    deinit_symbol_table(&table);
}

void adds_tests() {
    symbol_table table;
    init_symbol_table(&table);
    char buffer[256];

    strcpy(buffer, "adds w2, w3, #0");
    assert(0x31000062 == parse_instruction(buffer,&table,0));

    strcpy(buffer, "adds w4, w5, #1");
    assert(0x310004A4 == parse_instruction(buffer,&table,0));

    strcpy(buffer, "adds x10, x11, #1");
    assert(0xB100056A == parse_instruction(buffer,&table,0));

    deinit_symbol_table(&table);
}

void sub_tests() {
    symbol_table table;
    init_symbol_table(&table);
    char buffer[256];

    strcpy(buffer, "sub x20, x21, #1000");
    assert(0xd10fa2b4 == parse_instruction(buffer,&table,0));

    deinit_symbol_table(&table);
}

void subs_tests() {
    symbol_table table;
    init_symbol_table(&table);
    char buffer[256];

    strcpy(buffer, "subs w12, w13, #10");
    assert(0x710029AC == parse_instruction(buffer,&table,0));

    strcpy(buffer, "subs w14, w15, #20");
    assert(0x710051EE == parse_instruction(buffer,&table,0));

    strcpy(buffer, "subs xzr, x0, #5");
    assert(0xF100141F == parse_instruction(buffer,&table,0));

    deinit_symbol_table(&table);
}

void test_cmp() {
    char instr1[] = "cmp x0, x1";

    int32_t res1 = parse_instruction(instr1, NULL, 0);
    assert(res1 == 0xeb01001f);

    char instr2[] = "cmp w5, #10";
    int32_t res2 = parse_instruction(instr2, NULL, 0);
    assert(res2 == 0x710028bf);
}

void test_cmn() {
    char instr1[] = "cmn x2, x3";
    int32_t res1 = parse_instruction(instr1, NULL, 0);
    assert(res1 == 0xab03005f);

    char instr2[] = "cmn w4, #5";
    int32_t res2 = parse_instruction(instr2, NULL, 0);
    assert(res2 == 0x3100149f);
}

void test_neg() {
    char instr1[] = "neg x5, x6";
    int32_t res1 = parse_instruction(instr1, NULL, 0);
    assert(res1 == 0xcb0603e5);

    char instr2[] = "neg w10, w11";
    int32_t res2 = parse_instruction(instr2, NULL, 0);
    assert(res2 == 0x4b0b03ea);
}

void test_negs() {
    char instr1[] = "negs x12, x13";
    int32_t res1 = parse_instruction(instr1, NULL, 0);
    assert(res1 == 0xeb0d03ec);
}

void mov_tests() {
    char instr1[] = "movz x1, #1";
    int32_t res1 = parse_instruction(instr1, NULL, 0);
    printf("%0x\n",res1);
    //assert(res1 == 0xeb0d03ec);
}

void data_processing_tests() {
    printf("\nStarted Data Processing tests\n");
    madd_tests();
    msub_tests();
    mul_tests();
    mneg_tests();
    and_tests();
    add_tests();
    adds_tests();
    sub_tests();
    subs_tests();
    test_cmp();
    test_cmn();
    test_neg();
    test_negs();
    mov_tests();
    printf("Passed Data Processing tests\n");
}