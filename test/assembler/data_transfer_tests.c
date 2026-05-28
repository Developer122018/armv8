#include "../../assembler/lib/parser.h"

void run_test(char* msg, char* input_assembly, uint32_t expected_binary, uint32_t pc, symbol_table* table) {
    // Duplicate the string to preserve original
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%s", input_assembly);

    printf("[RUNNING] %s... ", msg);

    int32_t actual_binary = parse_instruction(buffer, table, pc);

    if ((uint32_t)actual_binary != expected_binary) {
        printf("\n ASSERTION FAILED!\n");
        printf("  Input:    \"%s\"\n", input_assembly);
        printf("  Expected: 0x%08X\n", expected_binary);
        printf("  Got:      0x%08X\n", (uint32_t)actual_binary);
        assert(0 && "Binary encoding mismatch!");
    }

    printf("PASSED (0x%08X)\n", expected_binary);
}

void data_transfer_tests() {
    symbol_table table;
    init_symbol_table(&table);

    // Add a mock label for testing Load Literals
    // Placed at address 0x1020 (which is PC + 32 bytes ahead)
    add_entry(&table, "my_loop", 0x1020);

    printf("================ STARTING ldr AND str UNIT TESTS ================\n\n");

    // Test 1: LDR (64-bit Unsigned Immediate Offset)
    // Layout: 1 sf 1 1 1 0 0 U 0 L [imm12] xn rt
    // ldr x0, [x1, #16] -> imm12 encoded as 16 / 8 = 2.
    run_test("64-bit Unsigned Load", "ldr x0 [x1 #16]", 0xF9400820, 0x1000, &table);

    // Test 2: STR (32-bit Unsigned Immediate Offset)
    // lstr w5, [x2, #16] -> imm12 encoded as 16 / 4 = 4.
    run_test("32-bit Unsigned Store", "str w5 [x2 #16]", 0xB9001045, 0x1000, &table);

    // Test 3: LDR (Omitted Offset defaults to 0)
    // ldr x10, [x11] -> imm12 encoded as 0.
    run_test("Omitted Offset Load", "ldr x10 [x11]", 0xF940016A, 0x1000, &table);

    // Test 4: STR (64-bit Pre-Indexed with negative offset)
    // str x2, [x3, #-16]! -> simm9 encoded as -16 (masked to 9 bits), I = 1.
    run_test("Pre-Indexed Store", "str x2 [x3 #-16]!", 0xF81F0C62, 0x1000, &table);

    // Test 5: LDR (32-bit Post-Indexed)
    // ldr w4, [x5], #8 -> simm9 encoded as 8, I = 0.
    run_test("Post-Indexed Load", "ldr w4 [x5] #8", 0xB84084A4, 0x1000, &table);

    // Test 6: STR (Register Offset)
    // str x0, [x1, x2] -> xm = 2, Bit 21 = 1.
    run_test("Register Offset Store", "str x0 [x1 x2]", 0xF8226820, 0x1000, &table);

    // Test 7: LDR (Load Literal using Label offset)
    // ldr x0, my_loop -> target 0x1020 - PC 0x1000 = 32 bytes offset.
    // simm19 encoded as 32 / 4 = 8.
    run_test("Load Literal (Label)", "ldr x0 my_loop", 0x58000100, 0x1000, &table);

    // Test 8: LDR (Load Literal using Immediate Address target)
    // ldr w1, #4076 -> target 4076 - PC 4096 = -20 bytes offset.
    // simm19 encoded as -20 / 4 = -5.
    run_test("Load Literal (Immediate)", "ldr w1 #4076", 0x18FFFEE1, 0x1000 + 16, &table);

    printf("\n================ ALL TESTS PASSED SUCCESSFULLY! ================\n");

    deinit_symbol_table(&table);
}