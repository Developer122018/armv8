#include "../lib/parser.h"
#include "../lib/parser_helpers.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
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

uint32_t make_reg_mul_intr(uint32_t x, char* operands, symbol_table* table) {
    char* operands_copy = strdup(operands); // for error messaged
    char* rd_r = strtok_r(NULL, " ", &operands);
    char* rn_r = strtok_r(NULL, " ", &operands);
    char* rm_r = strtok_r(NULL, " ", &operands);
    char* ra_r = strtok_r(NULL, " ", &operands);
    // NULL evaluates to 0 and anythign else evaluates to 1
    terminate_execution(!rd_r || !ra_r || !rn_r || !rm_r ,table,
        "madd requires 4 arguments, got too few: %s",operands_copy);         //checks too few arguments

    terminate_execution(strtok_r(NULL, " ", &operands) != NULL,
        table,"madd requires 4 arguments, got too many: %s", operands_copy); // checks too many arguments

    uint32_t sf = check_single_mode(table,4,rd_r,rn_r,rm_r,ra_r); // ensure they are all the same type

    //get the actual register values
    uint32_t rd = get_valid_register(table,rd_r);
    uint32_t rn = get_valid_register(table,rn_r);
    uint32_t rm = get_valid_register(table,rm_r);
    uint32_t ra = get_valid_register(table,ra_r);

    //create the instruction using the specification
    uint32_t instr = rd;
    instr |= rn<<5;
    instr |= ra<<10;
    instr |= x<<15;
    instr |= rm<<16;
    instr |= 0b0011011000<<21;
    instr |= sf<<31;
    return instr;
}


int32_t make_br_instr(char* operands) {
    unsigned int xn;
    sscanf(operands, "%u", &xn);
    xn &= mask_to_width(5);

    return (0xD61F << 16) | (xn << 5);
}

// TODO: fill in cases
int32_t parse_instruction(char* instruction, symbol_table* table) {
    // Separate opcode and operands by first space
    remove_commas(instruction);
    char* operands;
    char* opcode = strtok_r(instruction, " ", &operands);
    // For instructions with multiple operands, extract each one with `strtok_r(NULL, " ", &operands);`
    // For the last operand (or instructions with only one), `operands` can be used directly.

    // Data Processing
    if (equals(opcode, "add")) {
        // add rd, rn, <op2>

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
        //format: madd rd, rn, rm, ra
        // for madd , x = 0,
        make_reg_mul_intr(0,operands,table);

    } else if (equals(opcode, "msub")) {
        //format: madd rd, rn, rm, ra
        // for madd , x = 1,
        make_reg_mul_intr(0,operands,table);

    } else if (equals(opcode, "mul")) {

    } else if (equals(opcode, "mneg")) {

    // Branch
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