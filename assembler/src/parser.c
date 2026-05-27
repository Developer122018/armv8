#include "../lib/parser.h"
#include <stdlib.h>
#include <string.h>

int32_t parse_int(char* integer) {
    return strtol(integer, NULL, 0);
}

uint32_t mask_to_width(uint8_t width) {
    // Generate mask with mask_width by setting bit above to 1, then subtracting 1
    return (uint32_t) ((1ull << (width + 1)) - 1);
}

int32_t make_b_instr(char* operands, symbol_table* table) {
    // Get simm26 from label in lookup table
    uint32_t simm26 = lookup(table, operands) & mask_to_width(26);
    // TODO: assume lookup succeeds?

    return (0b101 << 26) | simm26;
}

int32_t make_br_instr(char* operands) {
    unsigned int xn;
    sscanf(operands, "%u", &xn);
    xn &= mask_to_width(5);

    return (0xD61F << 16) | (xn << 5);
}

// TODO: fill in cases
int32_t parse_instruction(char* instruction, symbol_table* table, uint32_t pc) {
    // Separate opcode and operands by first space
    char* operands;
    remove_commas(instruction);
    char* opcode = strtok_r(instruction, " ", &operands);
    // For instructions with multiple operands, extract each one with `strtok_r(NULL, " ", &operands);`
    // For the last operand (or instructions with only one), `operands` can be used directly.

    if (equals(opcode, "add")) {

    } else if (equals(opcode, "adds")) {

    } else if (equals(opcode, "sub")) {

    } else if (equals(opcode, "subs")) {

    } else if (equals(opcode, "cmp")) {

    } else if (equals(opcode, "cmn")) {

    } else if (equals(opcode, "neg")) {

    } else if (equals(opcode, "negs")) {

    } else if (equals(opcode, "and")) {

    } else if (equals(opcode, "ands")) {

    } else if (equals(opcode, "bic")) {

    } else if (equals(opcode, "bics")) {

    } else if (equals(opcode, "eor")) {

    } else if (equals(opcode, "orr")) {

    } else if (equals(opcode, "eon")) {

    } else if (equals(opcode, "orn")) {

    } else if (equals(opcode, "tst")) {

    } else if (equals(opcode, "movk")) {

    } else if (equals(opcode, "movn")) {

    } else if (equals(opcode, "movz")) {

    } else if (equals(opcode, "mov")) {

    } else if (equals(opcode, "mvn")) {

    } else if (equals(opcode, "madd")) {

    } else if (equals(opcode, "msub")) {

    } else if (equals(opcode, "mul")) {

    } else if (equals(opcode, "mneg")) {

    } else if (equals(opcode, "b")) {
        return make_b_instr(operands, table);
    } else if (strncmp(opcode, "b.", 2) == 0) {
        // Conditional branch - check opcode starts with "b."

    } else if (equals(opcode, "br")) {
        return make_br_instr(operands);
    } else if (equals(opcode, "str")) {

    } else if (equals(opcode, "ldr")) {

    } else {
        printf("ERROR: Invalid opcode in assembly instruction");
        exit(1);
    }
    return 0;
}