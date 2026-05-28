#include "../lib/parser.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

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


int32_t make_store(int L, int sf, int rt, char* operands)
{

    char *token1 = strtok(operands, " ");
    if (token1 == NULL || token1[0] != '[') {
        printf("ERROR: Malformed addressing mode\n");
        exit(1);
    }

    // Parse Xn from token1 (skip the initial '[')
    char* base_reg_str = token1;
    if (base_reg_str[0] == '[') {
        base_reg_str++;
    }

    // Skip the 'X' or 'W' register size prefix
    if (base_reg_str[0] == 'X' || base_reg_str[0] == 'W') {
        base_reg_str++;
    }
    int xn = atoi(base_reg_str);


    // Check if the bracket closed only contained one register
    int bracket_closed_early = (strchr(token1, ']') != NULL);


    char *token2 = strtok(NULL, " ");

    if (bracket_closed_early) {
        if (token2 != NULL && token2[0] == '#') {
            // Post index mode
            int offset = atoi(token2 + 1);
            int encoded_simm9 = offset & 0x1FF;
            return mk_sdt_prepost(sf, L, encoded_simm9, 0, xn, rt);
        } else {
            // Unsigned offset mode with 0 offset
            return mk_sdt_unsigned(sf, L, 0, xn, rt);
        }
    }
    else {
        if (token2 == NULL) {
            printf("ERROR: Missing closing bracket\n");
            exit(1);
        }

        if (token2[0] == '#') {
            int offset = atoi(token2 + 1);

            if (token2[strlen(token2) - 1] == '!') {
                // Pre indexed mode
                int encoded_simm9 = offset & 0x1FF;
                return mk_sdt_prepost(sf, L, encoded_simm9, 1, xn, rt);
            } else {
                // Unsigned mode offset
                int scale = (sf == 1) ? 8 : 4;

                if (offset % scale != 0) {
                    printf("ERROR: Unsigned offset must be a multiple of %d\n", scale);
                    exit(1);
                }

                int encoded_imm12 = offset / scale;
                return mk_sdt_unsigned(sf, L, encoded_imm12, xn, rt);
            }
        }
        else if (token2[0] == 'X' || token2[0] == 'x' ) {
            // Register offset mode
            int xm = atoi(token2 + 1);
            return mk_sdt_reg_offset(sf, L, xm, xn, rt);
        }
    }
    return 0;
}

int32_t make_load(int sf, int rt, char* operands, symbol_table* table, uint32_t pc)
{

    if (*operands == '[')
    {
        return make_store(1, sf, rt, operands);
    }
    else
    {
        // LOAD literal case
        char *token = strtok(operands, " ");
        if (token == NULL) {
            printf("ERROR: Missing literal target\n");
            exit(1);
        }

        int address = 0;
        if (token[0] == '#')
        {
            address = (int32_t)atoi(token + 1);
        }
        else if ((address = (int32_t)lookup(table, token)) != -1)
            ;
        else
        {
            printf("ERROR: Invalid address in assembly instruction");
            exit(1);
        }
        int32_t byte_offset = address - (int32_t)pc;

        // Validate 4-byte alignment (lowest 2 bits must be 0)
        if (byte_offset % 4 != 0)
        {
            printf("ERROR: Target address is not 4-byte aligned.\n");
            exit(1);
        }

        // Max positive byte offset: (2^18 - 1) * 4 = 1,048,572 bytes
        // Min negative byte offset: -(2^18) * 4   = -1,048,576 bytes
        if (byte_offset > 1048572 || byte_offset < -1048576)
        {
            printf("ERROR: Literal target out of 1MB range (Offset: %d bytes)\n", byte_offset);
            exit(1);
        }

        // divide byte offset by 4
        int32_t encoded_simm19 = byte_offset / 4;

        // Mask to 19 bits to remove sign-extension bits if negative
        encoded_simm19 &= 0x7FFFF;

        return mk_load_literal(sf, encoded_simm19, rt);
    }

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
        char* dest = strtok_r(NULL, " ", &operands);
        if (dest == NULL) { printf("ERROR: Missing destination register\n"); exit(1); }
        // Check for X or W register
        int sf = (dest[0] == 'X') ? 1 : 0;
        int rt = atoi(dest + 1);
        return make_store(0, sf, rt, operands);
    } else if (equals(opcode, "ldr")) {
        char* dest = strtok_r(NULL, " ", &operands);
        if (dest == NULL) { printf("ERROR: Missing target register\n"); exit(1); }
        // Check for X or W register
        int sf = (dest[0] == 'X') ? 1 : 0;
        int rt = atoi(dest + 1);
        return make_load(sf, rt, operands, table, pc);
    } else {
        printf("ERROR: Invalid opcode in assembly instruction");
        exit(1);
    }
    return 0;
}