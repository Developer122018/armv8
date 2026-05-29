#include "../lib/parser.h"
#include "../lib/parser_helpers.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

#define getRtSF char* dest = strtok_r(NULL, " ", &operands);\
    if (dest == NULL) { printf("ERROR: Missing destination register\n"); exit(1); } \
    int sf = (dest[0] == 'x') ? 1 : 0; \
    int rt = strtol(dest + 1, NULL , 10); \

int32_t parse_int(char* integer) {
    return strtol(integer, NULL, 0);
}

uint32_t mask_to_width(uint8_t width) {
    // Generate mask with mask_width by setting bit above to 1, then subtracting 1
    return (uint32_t) ((1ull << (width + 1)) - 1);
}

int32_t make_b_instr(char* operands, symbol_table* table) {
    // Get simm26 from label in lookup table
    uint32_t simm26 = lookup( table, operands) & mask_to_width(26);
    // TODO: assume lookup succeeds?

    return (0b101 << 26) | simm26;
}

int32_t make_b_cond_instr(char* opcode, char* operands, symbol_table* table)
{
    // Get condition code (cond) from opcode
    uint32_t cond = 0;
    if (equals(opcode, "b.eq")) {
        cond = 0b0000;
    } else if (equals(opcode, "b.ne")) {
        cond = 0b0001;
    } else if (equals(opcode, "b.ge")) {
        cond = 0b1010;
    } else if (equals(opcode, "b.lt")) {
        cond = 0b1011;
    } else if (equals(opcode, "b.gt")) {
        cond = 0b1100;
    } else if (equals(opcode, "b.le")) {
        cond = 0b1101;
    } else if (equals(opcode, "b.al")) {
        cond = 0b1110;
    } else {
        printf("ERROR: Invalid condition opcode in b.cond instruction");
        exit(1);
    }

    // Get simm19 from label in lookup table
    uint32_t simm19 = lookup(table, operands) & mask_to_width(19);

    return (0b10101 << 26) | (simm19 << 5) | cond;
}

int32_t make_br_instr(char* operands) {
    uint32_t xn;
    if (equals(operands, "xzr")) {
        xn = 0b11111;
    } else {
        // operands + 1 points to the next character after the 'x', which is a decimal number
        xn = strtol(operands + 1, NULL, 10) & mask_to_width(5);
    }

    return (0xD61F << 16) | (xn << 5);
}

int32_t make_reg_mul_intr(uint32_t x, char *operands) {
    char* operands_copy = strdup(operands); // for error messaged
    char* rd_r = strtok_r(NULL, " ", &operands);
    char* rn_r = strtok_r(NULL, " ", &operands);
    char* rm_r = strtok_r(NULL, " ", &operands);
    char* ra_r = strtok_r(NULL, " ", &operands);
    // NULL evaluates to 0 and anythign else evaluates to 1
    terminate_execution(!rd_r || !ra_r || !rn_r || !rm_r ,
        "Data processing mul-type got too few arguments: %s",operands_copy);         //checks too few arguments
    terminate_execution(strtok_r(NULL, " ", &operands)!= NULL,
        "Data processing mul-type got too many arguments: %s",operands_copy );      //checks too many arguments
    uint32_t sf = check_single_mode( 4,rd_r,rn_r,rm_r,ra_r); // ensure they are all the same type

    //get the actual register values
    uint32_t rd = get_valid_register(rd_r);
    uint32_t rn = get_valid_register(rn_r);
    uint32_t rm = get_valid_register(rm_r);
    uint32_t ra = get_valid_register(ra_r);

    //create the instruction using the specification
    int32_t instr = rd;
    instr |= rn<<5;
    instr |= ra<<10;
    instr |= x<<15;
    instr |= rm<<16;
    instr |= 0b0011011000<<21;
    instr |= sf<<31;

    return instr;
}

int32_t get_shift(char* shift) {
    // gives opc for a shift type
    if (equals("lsl",shift)) {
        return 0b00;
    }
    else if (equals("lsr",shift)) {
        return 0b01;
    }
    else if (equals("asr",shift)) {
        return 0b10;
    }
    else if (equals("ror",shift)) {
        return 0b11;
    }
    terminate_execution(1,"Incorrect shift type: %s",shift);
}

int32_t make_reg_bit_logic_instr(uint32_t opc, uint32_t N, char* operands) {
    // logical so bit 24 is 0 and bit 21 is N
    // since this is the bit-logic group which requires 0xxx and M = 1
    char* operands_copy = strdup(operands); // for error messaged
    char* rd_r = strtok_r(operands, " ", &operands);
    char* rn_r = strtok_r(NULL, " ", &operands);
    char* rm_r = strtok_r(NULL, " ", &operands);
    //either has value or null
    char* possible_shift = strtok_r(NULL, " ", &operands); // lsl/lsr/ror,asr
    char* imm_c = strtok_r(NULL, " ", &operands);  //#imm value
    int32_t imm;
    int32_t shift;

    if (possible_shift != NULL) {  //ensures that there is a shift
        shift = get_shift(possible_shift);
        terminate_execution(imm_c[0] != '#', "Incorrecectly formatted immediate: %s",imm_c);
        imm = strtol(imm_c+1,NULL,10); //ignores the #
    }
    else {  //no shift so set arb shift with shift value as 0
        shift = 0b00;
        imm = 0;
    }

    //get the actual register values
    uint32_t rd = get_valid_register(rd_r);
    uint32_t rn = get_valid_register(rn_r);
    uint32_t rm = get_valid_register(rm_r);

    int sf = check_single_mode(3,rd_r,rn_r,rm_r);
    terminate_execution((sf?imm>63: imm>31),"Shift too big for this instruction");

    //make speciifc opr according to instr
    int32_t opr = N;
    opr |= shift<<1;
    opr |= 0 << 3; // should not be required but putting in for clarity

    //making final instr
    int32_t instr;
    instr = rd;
    instr |= rn<<5;
    instr |= imm<<10;  // our imm is our operand
    instr |= rm<<16;
    instr |= opr<<21;
    instr |= 0b101<<25;
    instr |= 0b0 <<28;  // M = 0 should not be required but put in for clarity
    instr |= opc <<29;
    instr |= sf<<31;

    return instr;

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
    if (base_reg_str[0] == 'x' || base_reg_str[0] == 'w') {
        base_reg_str++;
    }
    int xn = strtol(base_reg_str, NULL, 10);


    // Check if the bracket closed only contained one register
    int bracket_closed_early = (strchr(token1, ']') != NULL);


    char *token2 = strtok(NULL, " ");

    if (bracket_closed_early) {
        if (token2 != NULL && token2[0] == '#') {
            // Post index mode
            int offset = strtol(token2 + 1, NULL, 10);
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
            int offset = strtol(token2 + 1, NULL, 10);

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
        else if (token2[0] == 'x' ) {
            // Register offset mode
            int xm = strtol(token2 + 1, NULL, 10);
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
            address = (int32_t)strtol(token + 1, NULL, 10);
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
        //opc = 00, N = 0
        return make_reg_bit_logic_instr(0b00,0b0,operands);

    } else if (equals(opcode, "ands")) {
        //opc = 11, N = 0
        return make_reg_bit_logic_instr(0b11,0b0,operands);

    } else if (equals(opcode, "bic")) {
        //opc = 00, N = 1
        return make_reg_bit_logic_instr(0b00,0b1,operands);

    } else if (equals(opcode, "bics")) {
        //opc = 11, N = 1
        return make_reg_bit_logic_instr(0b11,0b1,operands);

    } else if (equals(opcode, "eor")) {
        //opc = 10, N = 0
        return make_reg_bit_logic_instr(0b10,0b0,operands);

    } else if (equals(opcode, "orr")) {
        //opc = 01, N = 0
        return make_reg_bit_logic_instr(0b01,0b0,operands);

    } else if (equals(opcode, "eon")) {
        //opc = 10, N = 1
        return make_reg_bit_logic_instr(0b10,0b1,operands);

    } else if (equals(opcode, "orn")) {
        //opc = 01, N = 1
        return make_reg_bit_logic_instr(0b01,0b1,operands);

    } else if (equals(opcode, "tst")) {

    } else if (equals(opcode, "movk")) {

    } else if (equals(opcode, "movn")) {

    } else if (equals(opcode, "movz")) {

    } else if (equals(opcode, "mov")) {

    } else if (equals(opcode, "mvn")) {

    } else if (equals(opcode, "madd")) {
        //format: madd rd, rn, rm, ra
        // for madd , x = 0,
        return make_reg_mul_intr(0,operands);

    } else if (equals(opcode, "msub")) {
        //format: msub rd, rn, rm, ra
        // for msub , x = 1,
        return make_reg_mul_intr(1,operands);

    } else if (equals(opcode, "mul")) {
        //alias for madd rd, rn, rm, rzr
        //for madd , x=0
        char *operands_mul;
        //create new operands list with an extra instr taking the mode from the first reg, then input validation later will check if this is fine
        asprintf(&operands_mul, "%s%s%c%s", operands," ", operands[0], "zr");
        return make_reg_mul_intr(0,operands_mul);

    } else if (equals(opcode, "mneg")) {
        //alias for msub rd, rn, rm, rzr
        //for msub, x =1
        char *operands_mul;
        //create new operands list with an extra instr taking the mode from the first reg, then input validation later will check if this is fine
        asprintf(&operands_mul, "%s%s%c%s", operands," ", operands[0], "zr");
        return make_reg_mul_intr(1,operands_mul);

    // Branch
    } else if (equals(opcode, "b")) {
        return make_b_instr(operands, table);
    } else if (strncmp(opcode, "b.", 2) == 0) {
        // Conditional branch - check opcode starts with "b."
        return make_b_cond_instr(opcode, operands, table);
    } else if (equals(opcode, "br")) {
        return make_br_instr(operands);
    } else if (equals(opcode, "str")) {
        getRtSF
        return make_store(0, sf, rt, operands);
    } else if (equals(opcode, "ldr")) {
        getRtSF
        return make_load(sf, rt, operands, table, pc);
    } else {
        printf("ERROR: Invalid opcode in assembly instruction");
        exit(1);
    }
    return 0;
}