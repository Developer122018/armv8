#include "../../emulator/lib/instruction.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>

// These function make the appropriate instruction given the key parts

// Make a load literal instruction
static uint32_t mk_load_literal(int sf, int32_t simm19, int rt) {
    uint32_t instr = DT_LOAD_LITERAL << 31;
    if (sf) instr |= (1u << 30);
    instr |= ((simm19 & 0x7FFFF) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Make the base of a single data transfer instruction
static uint32_t sdt_base(int sf, int U, int L) {
    uint32_t instr = DT_SINGLE_DATA_TRANSFER << 31;
    if (sf) instr |= (1u << 30);
    instr |= (1u << 29) | (1u << 28) | (1u << 27);
    if (U) instr |= (0b1 << 24); // U MASK
    if (L) instr |= (0b1 << 22); // L MASK
    return instr;
}

// Make an unsigned immediate offset sdt instruction
static uint32_t mk_sdt_unsigned(int sf, int L, uint32_t imm12, int xn, int rt) {
    uint32_t instr = sdt_base(sf, 1, L);
    instr |= ((imm12 & 0xFFF) << 10);
    instr |= ((xn & 0x1F) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Make a register offset sdt instruction
static uint32_t mk_sdt_reg_offset(int sf, int L, int xm, int xn, int rt) {
    uint32_t instr = sdt_base(sf, 0, L);
    instr |= (0b1 << 21); // BIT 21 MASK
    instr |= ((xm & 0x1F) << 16);
    instr |= (1u << 14) | (1u << 13);
    instr |= ((xn & 0x1F) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Make a pre/post indexed sdt instruction
static uint32_t mk_sdt_prepost(int sf, int L, int32_t simm9, int I, int xn, int rt) {
    uint32_t instr = sdt_base(sf, 0, L);
    instr |= (((uint32_t)(simm9 & 0x1FF)) << 12);
    if (I) instr |= (0b1 << 11); // I MASK
    instr |= (1u << 10);
    instr |= ((xn & 0x1F) << 5);
    instr |= (rt & 0x1F);
    return instr;
}

// Load literal tests

void test_load_literal_64bit(void) {
    printf("\nStarting load literal 64-bit test...\n");

    struct machine m = init_machine();

    uint64_t val = 0xDEADBEEFCAFEBABE;
    memcpy(&m.memory[0x100], &val, 8);
    m.registers[PC] = 0x00;

    transfer_data(&m, (int32_t)mk_load_literal(1, 0x40, 2));

    // Check if val correctly loaded into regsiter 2 in 64 bit mode
    assert(m.registers[2] == (int64_t)val);

    terminate_machine(&m, stdout);

    printf("Passed load literal 64-bit test.\n");
}

void test_load_literal_32bit(void) {
    printf("\nStarting load literal 32-bit test...\n");

    struct machine m = init_machine();
    uint32_t val = 0xCAFEBABE;
    memcpy(&m.memory[0x100], &val, 4);
    m.registers[PC] = 0x00;

    transfer_data(&m, (int32_t)mk_load_literal(0, 0x40, 3));

    // Check if val correctly loaded into register 3 in 32 bit mode, so first 32 bits are 0
    assert((m.registers[3] >> 32) == 0);
    assert((m.registers[3] & 0xFFFFFFFF) == val);

    terminate_machine(&m, stdout);
    printf("Passed load literal 32-bit test.\n");
}

void test_load_literal_negative_offset(void) {
    printf("\nStarting load literal negative offset test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x123456789ABCDEF0;
    /// PC=0x200, simm19=-4 => target = 0x200 + (-4 * 4) = 0x1F0
    memcpy(&m.memory[0x1F0], &val, 8);
    m.registers[PC] = 0x200;

    transfer_data(&m, (int32_t)mk_load_literal(1, -4, 5));

    // Check if val correctly loaded into register 5 even when offset is negative
    assert(m.registers[5] == (int64_t)val);

    terminate_machine(&m, stdout);
    printf("Passed load literal negative offset test.\n");
}

void test_load_literal_zr_ignored(void) {
    printf("\nStarting load literal ZR destination ignored test...\n");

    struct machine m = init_machine();
    uint64_t val = 0xFFFFFFFFFFFFFFFF;
    memcpy(&m.memory[0x100], &val, 8);
    m.registers[PC] = 0x00;
    int64_t zr_before = m.registers[ZR];

    transfer_data(&m, (int32_t)mk_load_literal(1, 0x40, ZR));

    // Check that ZR has not changed value due to load
    assert(m.registers[ZR] == zr_before);

    terminate_machine(&m, stdout);
    printf("Passed load literal ZR destination ignored test.\n");
}

// unsigned offset tests

void test_unsigned_offset_load_64(void) {
    printf("\nStarting unsigned offset load 64-bit test...\n");

    struct machine m = init_machine();
    uint64_t val = 0xAABBCCDDEEFF0011;
    memcpy(&m.memory[0x208], &val, 8);
    m.registers[1] = 0x200;

    transfer_data(&m, (int32_t)mk_sdt_unsigned(1, 1, 1, 1, 4));

    // Check if val loaded into register 4 using an unsigned offset in 64 bit mode
    for (size_t i = 0; i < REGISTER_COUNT - 3; i++) {
        printf("R%lu: 0x%ld\n", i, m.registers[i]);
    }
    assert(m.registers[4] == (int64_t)val);

    terminate_machine(&m, stdout);
    printf("Passed unsigned offset load 64-bit test.\n");
}

void test_unsigned_offset_load_32(void) {
    printf("\nStarting unsigned offset load 32-bit test...\n");

    struct machine m = init_machine();
    uint32_t val = 0x11223344;
    /* base=0x300, imm12=2 => uoffset=2*4=8 => addr=0x308 */
    memcpy(&m.memory[0x308], &val, 4);
    m.registers[2] = 0x300;

    transfer_data(&m, (int32_t)mk_sdt_unsigned(0, 1, 2, 2, 5));

    // Check if val loaded into register 5 using an unsigned offset in 32 bit mode
    // The top 32 bits of the register must be zero
    assert((m.registers[5] >> 32) == 0);
    assert((m.registers[5] & 0xFFFFFFFF) == val);

    terminate_machine(&m, stdout);
    printf("Passed unsigned offset load 32-bit test.\n");
}

void test_unsigned_offset_store_64(void) {
    printf("\nStarting unsigned offset store 64-bit test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x0102030405060708;
    m.registers[6] = (int64_t)val;
    m.registers[3] = 0x400;
    // imm12=3 => uoffset=3*8=24 => addr=0x418

    transfer_data(&m, (int32_t)mk_sdt_unsigned(1, 0, 3, 3, 6));

    uint64_t read_back = 0;
    memcpy(&read_back, &m.memory[0x418], 8);

    // Check that the contents of register 6 were loaded into memory address 0x418
    assert(read_back == val);

    terminate_machine(&m, stdout);
    printf("Passed unsigned offset store 64-bit test.\n");
}

void test_unsigned_offset_store_32(void) {
    printf("\nStarting unsigned offset store 32-bit test...\n");

    struct machine m = init_machine();

    m.registers[7] = (int64_t)0xDEADBEEFCAFEBABE;
    m.registers[4] = 0x500;
    // imm12=0 => addr=0x500

    transfer_data(&m, (int32_t)mk_sdt_unsigned(0, 0, 0, 4, 7));

    uint32_t read_back = 0;
    memcpy(&read_back, &m.memory[0x500], 4);

    // Check only the lower 32 bits of register 7 are stored in memory address 0x500
    assert(read_back == 0xCAFEBABE);

    terminate_machine(&m, stdout);
    printf("Passed unsigned offset store 32-bit test.\n");
}

// register offset tests
void test_register_offset_load(void) {
    printf("\nStarting register offset load test...\n");

    struct machine m = init_machine();
    uint64_t val = 0xFEDCBA9876543210;
    m.registers[1] = 0x600;  // xn
    m.registers[2] = 0x20;   // xm => addr = 0x620
    memcpy(&m.memory[0x620], &val, 8);

    transfer_data(&m, (int32_t)mk_sdt_reg_offset(1, 1, 2, 1, 8));

    // Check that regsiter 8 loaded the value from the memory address 0x620
    assert(m.registers[8] == (int64_t)val);

    terminate_machine(&m, stdout);
    printf("Passed register offset load test.\n");
}

void test_register_offset_store(void)
{
    printf("\nStarting register offset store test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x1122334455667788;
    m.registers[9] = (int64_t)val;
    m.registers[1] = 0x700;  // xn
    m.registers[2] = 0x10;   // xm => addr = 0x710

    transfer_data(&m, (int32_t)mk_sdt_reg_offset(1, 0, 2, 1, 9));

    uint64_t read_back = 0;
    memcpy(&read_back, &m.memory[0x710], 8);

    // Check that the value in register 9 was stored into memory address 0x710
    assert(read_back == val);

    terminate_machine(&m, stdout);
    printf("Passed register offset store test.\n");
}

// pre indexed tests
void test_pre_indexed_load(void) {
    printf("\nStarting pre-indexed load test...\n");

    struct machine m = init_machine();
    uint64_t val = 0xABCDEF0123456789;
    m.registers[1] = 0x800;
    // simm9=8 => addr = 0x808
    memcpy(&m.memory[0x808], &val, 8);

    transfer_data(&m, (int32_t)mk_sdt_prepost(1, 1, 8, 1, 1, 10));

    // Check that val has been loaded into register 10 and the value of Xn has been updated
    assert(m.registers[10] == (int64_t)val);
    assert(m.registers[1]  == 0x808);

    terminate_machine(&m, stdout);
    printf("Passed pre-indexed load test.\n");
}

void test_pre_indexed_store(void) {
    printf("\nStarting pre-indexed store test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x5555555555555555;
    m.registers[11] = (int64_t)val;
    m.registers[2]  = 0x900;
    // simm9=16 => addr = 0x910

    transfer_data(&m, (int32_t)mk_sdt_prepost(1, 0, 16, 1, 2, 11));

    uint64_t read_back = 0;
    memcpy(&read_back, &m.memory[0x910], 8);

    // Check that value in register 11 is stored to memory address 0x910
    // Also make sure Xn is updated
    assert(read_back == val);
    assert(m.registers[2] == 0x910);

    terminate_machine(&m, stdout);
    printf("Passed pre-indexed store test.\n");
}

void test_pre_indexed_negative_simm9(void) {
    printf("\nStarting pre-indexed negative simm9 test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x9999999999999999;
    m.registers[3] = 0xA00;
    // simm9=-8 => addr = 0x9F8
    memcpy(&m.memory[0x9F8], &val, 8);

    transfer_data(&m, (int32_t)mk_sdt_prepost(1, 1, -8, 1, 3, 12));

    // Check val has been loaded into register 12 with a negative offset
    // Also make sure Xn has been updated
    assert(m.registers[12] == (int64_t)val);
    assert(m.registers[3]  == 0x9F8);

    terminate_machine(&m, stdout);
    printf("Passed pre-indexed negative simm9 test.\n");
}

// post indexed tests
void test_post_indexed_load(void) {
    printf("\nStarting post-indexed load test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x1234567890ABCDEF;
    m.registers[4] = 0xB00;
    // addr = 0xB00
    memcpy(&m.memory[0xB00], &val, 8);

    transfer_data(&m, (int32_t)mk_sdt_prepost(1, 1, 16, 0, 4, 13));

    // Check val has been loaded into register 13 from address before update
    // Also make sure Xn has been updated
    assert(m.registers[13] == (int64_t)val);
    assert(m.registers[4]  == 0xB10);

    terminate_machine(&m, stdout);
    printf("Passed post-indexed load test.\n");
}

void test_post_indexed_store(void) {
    printf("\nStarting post-indexed store test...\n");

    struct machine m = init_machine();
    uint64_t val = 0xAAAAAAAAAAAAAAAA;
    m.registers[14] = (int64_t)val;
    m.registers[5]  = 0xC00;
    // addr = 0xC00

    transfer_data(&m, (int32_t)mk_sdt_prepost(1, 0, 8, 0, 5, 14));

    uint64_t read_back = 0;
    memcpy(&read_back, &m.memory[0xC00], 8);

    // Check value in register 14 has been stored at memory address 0xC00
    // Also make sure Xn has been updated
    assert(read_back == val);
    assert(m.registers[5] == 0xC08);

    terminate_machine(&m, stdout);
    printf("Passed post-indexed store test.\n");
}

void test_post_indexed_negative_simm9(void) {
    printf("\nStarting post-indexed negative simm9 test...\n");

    struct machine m = init_machine();
    uint64_t val = 0xBBBBBBBBBBBBBBBB;
    m.registers[6] = 0xD00;
    // addr = 0xD00
    memcpy(&m.memory[0xD00], &val, 8);

    transfer_data(&m, (int32_t)mk_sdt_prepost(1, 1, -16, 0, 6, 15));

    // Check val has been loaded into register 15 from address before update
    // Also make sure Xn has been updated
    assert(m.registers[15] == (int64_t)val);
    assert(m.registers[6]  == 0xCF0);

    terminate_machine(&m, stdout);
    printf("Passed post-indexed negative simm9 test.\n");
}

// edge case tests
void test_store_does_not_modify_rt(void) {
    printf("\nStarting store does not modify rt test...\n");

    struct machine m = init_machine();
    uint64_t val = 0x1111111111111111;
    m.registers[16] = (int64_t)val;
    m.registers[7]  = 0xE00;

    transfer_data(&m, (int32_t)mk_sdt_unsigned(1, 0, 0, 7, 16));

    // Checks that a store using register 16 doesnt change its value
    assert(m.registers[16] == (int64_t)val);

    terminate_machine(&m, stdout);
    printf("Passed store does not modify rt test.\n");
}

void test_32bit_load_zero_extends(void) {
    printf("\nStarting 32-bit load zero extends upper bits test...\n");

    struct machine m = init_machine();
    m.registers[17] = (int64_t)0xFFFFFFFFFFFFFFFF;  /* pre-dirty */
    uint32_t small  = 0x12345678U;
    m.registers[8]  = 0xF00;
    memcpy(&m.memory[0xF00], &small, 4);

    transfer_data(&m, (int32_t)mk_sdt_unsigned(0, 1, 0, 8, 17));

    // Checks that register 17's top 32 bits are 0 when a 32 bit load is performed into it
    assert((m.registers[17] >> 32) == 0);
    assert((m.registers[17] & 0xFFFFFFFF) == small);

    terminate_machine(&m, stdout);
    printf("Passed 32-bit load zero extends upper bits test.\n");
}

void test_load_preserves_other_registers(void) {
    printf("\nStarting load preserves other registers test...\n");

    struct machine m = init_machine();
    for (int i = 0; i < REGISTER_COUNT; i++) m.registers[i] = 0x1234567812345678;
    m.registers[PC] = 0x00;
    uint64_t val = 0xDEADBEEFDEADBEEF;
    memcpy(&m.memory[0x100], &val, 8);

    transfer_data(&m, (int32_t)mk_load_literal(1, 0x40, 2));

    // Checks that all register except for 2 and PC are unaffected by a load into
    for (int i = 0; i < REGISTER_COUNT; i++) {
        if (i == 2 || i == PC) continue;   /* skip rt and PC */
        assert(m.registers[i] == 0x1234567812345678);
    }

    terminate_machine(&m, stdout);
    printf("Passed load preserves other registers test.\n");
}

// run all the tests

void test_transfer_data(void) {
    test_load_literal_64bit();
    test_load_literal_32bit();
    test_load_literal_negative_offset();
    test_load_literal_zr_ignored();

    test_unsigned_offset_load_64();
    test_unsigned_offset_load_32();
    test_unsigned_offset_store_64();
    test_unsigned_offset_store_32();

    test_register_offset_load();
    test_register_offset_store();

    test_pre_indexed_load();
    test_pre_indexed_store();
    test_pre_indexed_negative_simm9();

    test_post_indexed_load();
    test_post_indexed_store();
    test_post_indexed_negative_simm9();

    test_store_does_not_modify_rt();
    test_32bit_load_zero_extends();
    test_load_preserves_other_registers();
}
