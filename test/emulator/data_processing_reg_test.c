#include "../../emulator/lib/instruction.h"
#include <assert.h>

uint32_t make_reg_mul_intr(uint32_t sf,uint32_t rm, uint32_t x, uint32_t ra, uint32_t rn, uint32_t rd) {
    uint32_t instr = rd;
    instr |= rn<<5;
    instr |= ra<<10;
    instr |= x<<15;
    instr |= rm<<16;
    instr |= 0b0011011000<<21;
    instr |= sf<<31;
    return instr;
}

uint32_t make_reg_bit_intr(uint32_t sf, uint32_t opc, uint32_t M, uint32_t opr, uint32_t rm, uint32_t operand, uint32_t rn, uint32_t rd) {
    uint32_t instr = rd;
    instr |= rn<<5;
    instr |= operand<<10;
    instr |= rm<<16;
    instr |= opr<<21;
    instr |= 0b101<<25;
    instr |= M<<28;
    instr |= opc<<29;
    instr |= sf<<31;
    return instr;
}

void test_reg_bit_logic() {
    struct machine em = init_machine();

    //rm = 1, rn= 3, rd = 4
    em.registers[1] = 0x12345678ULL; // rm = 1
    em.registers[3] = 3;

    //32 bits
    int32_t instr = make_reg_bit_intr(0,0,0,0b0001,1,0,3,4);
    process_data_reg(&em,instr);
    assert(em.registers[4] == (0xEDCBA987ULL & 3));

    em.registers[1] = 0xFFFFFFFF0000000FULL;
    instr = make_reg_bit_intr(0,0,0,0b0000,1,4,3,4);
    process_data_reg(&em,instr);
    assert(em.registers[4] == 0);

}

void test_reg_mul() {
    struct machine em = init_machine();
    em.registers[1] = 1;
    em.registers[2] = 2;
    em.registers[3] = 3;
    em.registers[4] = 4;
    //rm = 1, ra = 2, rn= 3, rd = 4

    //32 bits
    int32_t instr = 0b000;
    instr = make_reg_mul_intr(0,1,0,2,3,4);
    process_data_reg(&em,instr);
    // 2+   (3*1)
    assert(em.registers[4] == 5);
    instr = make_reg_mul_intr(0,1,1,2,3,4);
    process_data_reg(&em,instr);
    //2- 3*1
    assert(em.registers[4] == -1);

    // 64 bits
    instr = make_reg_mul_intr(1,1,0,2,3,4);
    process_data_reg(&em,instr);
    // 2+   (3*4)
    assert(em.registers[4] == 5);

    instr = make_reg_mul_intr(1,1,1,2,3,4);
    process_data_reg(&em,instr);
    //2- 3*1
    assert(em.registers[4] == -1);
    terminate_machine(&em,stdout);
}

void data_processing_register_tests() {
    test_reg_mul();
    test_reg_bit_logic();
    printf("\nAll data processing tests passed!\n");
}
