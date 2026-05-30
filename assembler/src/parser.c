#include "../lib/parser.h"
#include "../lib/parser_helpers.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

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

    free(operands_copy);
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
    if (equals("lsr",shift)) {
        return 0b01;
    }
    if (equals("asr",shift)) {
        return 0b10;
    }
    if (equals("ror",shift)) {
        return 0b11;
    }

    printf("Incorrect shift type: %s\n",shift);
    exit(1);

}


int32_t make_data_processing_reg_instr(uint32_t opc, uint32_t N, uint32_t M, uint32_t bit_24,
                                        char* operands, char* rd_r, char* rn_r, char* rm_r) {  // for either bit logic or arithmetic

    //either has value or null
    char* possible_shift = strtok_r(NULL, " ", &operands); // lsl/lsr/ror,asr
    char* imm_c = strtok_r(NULL, " ", &operands);  //#imm value
    //if no shift, then shift with shift value as 0
    int32_t imm =0;
    int32_t shift =0;

    if (possible_shift != NULL) {  //ensures that there is a shift
        shift = get_shift(possible_shift);
        terminate_execution(imm_c[0] != '#', "Incorrecectly formatted immediate: %s",imm_c);
        imm = strtol(imm_c+1,NULL,10); //ignores the #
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
    opr |= bit_24 << 3; // should not be required but putting in for clarity

    //making final instr
    int32_t instr;
    instr = rd;
    instr |= rn<<5;
    instr |= imm<<10;  // our imm is our operand
    instr |= rm<<16;
    instr |= opr<<21;
    instr |= 0b101<<25;
    instr |= M <<28;
    instr |= opc <<29;
    instr |= sf<<31;

    return instr;
}

int32_t make_data_processing_imm_instr(uint32_t opc, uint32_t opi, char* operands, char* rd_r, char* rn_r, char* imm) {
    //lsl and shift of either 0 or 12 which determines sh

    //pass in the imm value withput the #
    char* shift_type = strtok_r(NULL, " ", &operands);
    char* shift_val = strtok_r(NULL, " ", &operands);

    uint32_t rd = get_valid_register(rd_r);
    uint32_t rn = get_valid_register(rn_r);
    int sf = check_single_mode(2,rd_r,rn_r);

    // When no shift occuring, use shift of 0
    int32_t sh = 0;
    int32_t imm12 = strtol(imm,NULL,10);

    if (shift_type != NULL) {  // shift occurs
        terminate_execution(!(equals(shift_type ,"lsl")), "Incorrect shift used with this instr. Can only use lsl, used:%s", shift_type);

        if (equals(shift_val, "#0")){ sh = 0;}
        else if (equals(shift_val, "#12")){ sh = 1;}
        else {
            printf("Illegal shift to this instruction: %s",shift_val);
            exit(1);
        }
    }

    terminate_execution(imm12>=pow(2,12),"The immediate value %s is too large.",imm);

    //make instruction
    int32_t instr;
    instr = rd;
    instr |= rn<<5;
    instr |= imm12<<10;
    instr |= sh<<22;
    instr |= opi<<23;
    instr |= 0b100<< 26;
    instr|= opc<<29;
    instr|= sf<<31;

    return instr;

    }

int32_t make_wide_move_instr(uint8_t opc, char* operands) {
    char* rd_r = strtok_r(NULL, " ", &operands);
    char* imm = strtok_r(NULL, " ", &operands);
    char* possible_shift = strtok_r(NULL, " ", &operands);

    int sf = check_single_mode(1, rd_r);
    uint32_t rd = get_valid_register(rd_r);
    uint16_t imm16 = strtol(imm + 1, NULL, 10); // Skip '#'
    uint8_t hw = 0;

    terminate_execution(imm16 >= pow(2,16),"The immediate value %s is too large.", imm);

    if (possible_shift != NULL) {
        terminate_execution(!(equals(possible_shift ,"lsl")),
            "Incorrect shift type: %s. Can only use lsl in wide move.", possible_shift);
        hw = strtol(operands + 1, NULL, 10) / 16; // Skip '#'
    }

    return sf << 31 | opc << 29 | 0b100101 << 23 | hw << 21 | imm16 << 5 | rd;
}

int32_t make_data_processing_arithmetic_instr(uint32_t opc, char* operands) {
    // this deals with both reg type and imm type
    char* rd_r = strtok_r(operands, " ", &operands);
    char* rn_r = strtok_r(NULL, " ", &operands);
    char* maybe_rm_r = strtok_r(NULL, " ", &operands);

    // M = 0,opr starts with 1 and
    if (maybe_rm_r[0] == '#') {
        // immediate type
        //opi = 010
        return make_data_processing_imm_instr(opc,0b010,operands,rd_r,rn_r,maybe_rm_r+1);
    }
    else {
        // register type
        //  N = 0, M = 0, bit_24 = 1,
        return make_data_processing_reg_instr(opc,0,0,1,operands, rd_r, rn_r, maybe_rm_r);
    }
}

int32_t make_reg_bit_logic_instr(uint32_t opc, uint32_t N, char* operands) {
    // this instr type only deals with register type
    char* rd_r = strtok_r(operands, " ", &operands);
    char* rn_r = strtok_r(NULL, " ", &operands);
    char* rm_r = strtok_r(NULL, " ", &operands);
    //M = 0 and bit_24 =0 from spec
    return make_data_processing_reg_instr(opc, N, 0b0, 0b0, operands, rd_r, rn_r, rm_r);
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

int32_t parse_instruction(char* instruction, symbol_table* table, uint32_t pc) {
    remove_commas(instruction);

    // Separate opcode and operands by first space
    char* operands;
    char* opcode = strtok_r(instruction, " ", &operands);
    // For instructions with multiple operands, extract each one with `strtok_r(NULL, " ", &operands);`
    // For the last operand (or instructions with only one), `operands` can be used directly.

    // Data Processing
    if (equals(opcode, "add")) {
        // add rd, rn, <op2>
        //opc = 00
        return make_data_processing_arithmetic_instr(0b00,operands);

    } if (equals(opcode, "adds")) {
        // adds rd, rn, <op2>
        //opc = 01
        return make_data_processing_arithmetic_instr(0b01,operands);
    } if (equals(opcode, "sub")) {
        // sub rd, rn, <op2>
        //opc = 10
        return make_data_processing_arithmetic_instr(0b10,operands);

    } if (equals(opcode, "subs")) {
        // subs rd, rn, <op2>
        //opc = 11
        return make_data_processing_arithmetic_instr(0b11,operands);

    } if (equals(opcode, "cmp")) {
        // subs xzr, rn, rm
        // opc = 11
        char *operands_cmp;
        asprintf(&operands_cmp, "%czr %s", operands[0], operands);
        int32_t res = make_data_processing_arithmetic_instr(0b11, operands_cmp);
        free(operands_cmp);
        return res;

    } if (equals(opcode, "cmn")) {
        // adds xzr, rn, rm
        // opc = 0b01
        char *operands_cmn;
        asprintf(&operands_cmn, "%czr %s", operands[0], operands);
        int32_t res = make_data_processing_arithmetic_instr(0b01, operands_cmn);
        free(operands_cmn);
        return res;

    } if (equals(opcode, "neg")) {
        //sub rd, xzr, rm
        //opc = 10
        char* rd_r = strtok_r(NULL, " ", &operands);
        char *operands_neg;
        asprintf(&operands_neg, "%s %czr %s", rd_r, rd_r[0], operands);
        int32_t res = make_data_processing_arithmetic_instr(0b10, operands_neg);
        free(operands_neg);
        return res;

    } if (equals(opcode, "negs")) {
        //subs rd, xzr, rm
        //opc = 11
        char* rd_r = strtok_r(NULL, " ", &operands);
        char *operands_neg;
        asprintf(&operands_neg, "%s %czr %s", rd_r, rd_r[0], operands);
        int32_t res = make_data_processing_arithmetic_instr(0b11, operands_neg);
        free(operands_neg);
        return res;

    } if (equals(opcode, "and")) {
        //opc = 00, N = 0
        return make_reg_bit_logic_instr(0b00,0b0,operands);

    } if (equals(opcode, "ands")) {
        //opc = 11, N = 0
        return make_reg_bit_logic_instr(0b11,0b0,operands);

    } if (equals(opcode, "bic")) {
        //opc = 00, N = 1
        return make_reg_bit_logic_instr(0b00,0b1,operands);

    } if (equals(opcode, "bics")) {
        //opc = 11, N = 1
        return make_reg_bit_logic_instr(0b11,0b1,operands);

    } if (equals(opcode, "eor")) {
        //opc = 10, N = 0
        return make_reg_bit_logic_instr(0b10,0b0,operands);

    } if (equals(opcode, "orr")) {
        //opc = 01, N = 0
        return make_reg_bit_logic_instr(0b01,0b0,operands);

    } if (equals(opcode, "eon")) {
        //opc = 10, N = 1
        return make_reg_bit_logic_instr(0b10,0b1,operands);

    } if (equals(opcode, "orn")) {
        //opc = 01, N = 1
        return make_reg_bit_logic_instr(0b01,0b1,operands);
    }
    if (equals(opcode, "tst")) { // `tst rn, <op2>` is alias of `ands rzr, rn, <op2>`
        char* operands_ands;
        asprintf(&operands_ands, "%czr %s", operands[0], operands); // operands[0] is 'x' or 'w'
        int32_t res = make_reg_bit_logic_instr(0b11, 0b0, operands_ands);
        free(operands_ands);
        return res;
    }
    if (equals(opcode, "movk")) {
        return make_wide_move_instr(0b11, operands);
    }
    if (equals(opcode, "movn")) {
        return make_wide_move_instr(0b00, operands);
    }
    if (equals(opcode, "movz")) {
        return make_wide_move_instr(0b10, operands);
    }
    if (equals(opcode, "mov")) { // `mov rd, rm` is alias of `orr rd, rzr, rm`
        char* operands_orr;
        char* rd_r = strtok_r(NULL, " ", &operands);
        asprintf(&operands_orr, "%s %czr %s", rd_r, rd_r[0], operands); // rd_r[0] is 'x' or 'w'
        int32_t res = make_reg_bit_logic_instr(0b01, 0b0, operands_orr);
        free(operands_orr);
        return res;
    }
    if (equals(opcode, "mvn")) { // `mvn rd, <op2>` is alias of `orn rd, rzr, <op2>`
        char* operands_orn;
        char* rd_r = strtok_r(NULL, " ", &operands);
        asprintf(&operands_orn, "%s %czr %s", rd_r, rd_r[0], operands); // rd_r[0] is 'x' or 'w'
        int32_t res = make_reg_bit_logic_instr(0b01, 0b1, operands_orn);
        free(operands_orn);
        return res;
    }
    if (equals(opcode, "madd")) {
        //format: madd rd, rn, rm, ra
        //for madd , x = 0,
        return make_reg_mul_intr(0,operands);

    } if (equals(opcode, "msub")) {
        //format: msub rd, rn, rm, ra
        //for msub , x = 1,
        return make_reg_mul_intr(1,operands);

    } if (equals(opcode, "mul")) {
        //alias for madd rd, rn, rm, rzr
        //for madd , x=0
        char *operands_mul;
        //create new operands list with an extra instr taking the mode from the first reg,
        //then input validation later will check if this is fine
        asprintf(&operands_mul, "%s%s%czr", operands," ", operands[0]);
        int32_t res = make_reg_mul_intr(0,operands_mul);
        free(operands_mul);
        return res;

    } if (equals(opcode, "mneg")) {
        //alias for msub rd, rn, rm, rzr
        //for msub, x =1
        char *operands_mneg;
        //create new operands list with an extra instr taking the mode from the first reg,
        //then input validation later will check if this is fine
        asprintf(&operands_mneg, "%s%s%czr", operands," ", operands[0]);
        int32_t res = make_reg_mul_intr(1,operands_mneg);
        free(operands_mneg);
        return res;

    // Branch
    } if (equals(opcode, "b")) {
        return make_b_instr(operands, table);
    } if (strncmp(opcode, "b.", 2) == 0) {
        // Conditional branch - check opcode starts with "b."
        return make_b_cond_instr(opcode, operands, table);
    } if (equals(opcode, "br")) {
        return make_br_instr(operands);
    } if (equals(opcode, "str")) {
        getRtSF
        return make_store(0, sf, rt, operands);
    } if (equals(opcode, "ldr")) {
        getRtSF
        return make_load(sf, rt, operands, table, pc);
    } else {
        printf("ERROR: Invalid opcode in assembly instruction");
        exit(1);
    }
    return 0;
}