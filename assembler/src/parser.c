#include "../lib/parser.h"
#include "../lib/parser_helpers.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#define getRtSF char* dest = strtok_r(operands,   " ,\r\n", &operands);\
    if (dest == NULL) { fprintf(stderr,"ERROR: Missing destination register\n"); exit(1); } \
    int sf = (dest[0] == 'x') ? 1 : 0; \
    int rt = parse_int(dest + 1); \

int32_t make_reg_mul_intr(uint32_t x, char *operands) {
    char* operands_copy = strdup(operands); // for error messaged
    char* rd_r = strtok_r(operands,   " ,", &operands);
    char* rn_r = strtok_r(NULL,   " ,", &operands);
    char* rm_r = strtok_r(NULL,   " ,", &operands);
    char* ra_r = strtok_r(NULL,   " ,", &operands);
    // NULL evaluates to 0 and anythign else evaluates to 1
    terminate_execution(!rd_r || !ra_r || !rn_r || !rm_r ,
        "Data processing mul-type got too few arguments: %s",operands_copy);         //checks too few arguments
    terminate_execution(strtok_r(NULL,   " ,", &operands)!= NULL,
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

    fprintf(stderr,"Incorrect shift type: %s\n",shift);
    exit(1);

}


int32_t make_data_processing_reg_instr(uint32_t opc, uint32_t N, uint32_t M, uint32_t bit_24,
                                        char* operands, char* rd_r, char* rn_r, char* rm_r) {  // for either bit logic or arithmetic

    //either has value or null
    char* possible_shift = strtok_r(operands,   " ,", &operands); // lsl/lsr/ror,asr
    char* imm_c = strtok_r(NULL,   " ,", &operands);  //#imm value
    //if no shift, then shift with shift value as 0

    int32_t imm =0;
    int32_t shift =0;

    if (possible_shift != NULL) {  //ensures that there is a shift
        shift = get_shift(possible_shift);
        terminate_execution(imm_c[0] != '#', "Incorrecectly formatted immediate: %s",imm_c);
        imm = parse_int(imm_c + 1); // Skip '#'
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
    char* shift_type = strtok_r(operands,   " ,", &operands);
    char* shift_val = strtok_r(NULL,   " ,", &operands);

    uint32_t rd = get_valid_register(rd_r);
    uint32_t rn = get_valid_register(rn_r);
    int sf = check_single_mode(2,rd_r,rn_r);

    // When no shift occuring, use shift of 0
    int32_t sh = 0;
    int32_t imm12 = parse_int(imm);

    if (shift_type != NULL) {  // shift occurs
        terminate_execution(!(equals(shift_type ,"lsl")), "Incorrect shift used with this instr. Can only use lsl, used:%s", shift_type);

        //FIX: ignore ! and other random chars after the imm value
        if (strncmp(shift_val, "#0",2)==0){ sh = 0;}
        else if (strncmp(shift_val, "#12",3)==0){ sh = 1;}
        else {
            fprintf(stderr,"Illegal shift to this instruction: %s",shift_val);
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
    char* rd_r = strtok_r(operands,   " ,", &operands);
    char* imm = strtok_r(NULL,   " ,", &operands);
    char* possible_shift = strtok_r(NULL,   " ,", &operands);

    terminate_execution(rd_r == NULL || imm == NULL, "Missing operands for wide move\n");

    int sf = check_single_mode(1, rd_r);
    uint32_t rd = get_valid_register(rd_r);

    int32_t raw_imm = parse_int(imm + 1); // skip '#'
    terminate_execution(raw_imm < 0 || raw_imm > 65535, "The immediate value %s is out of range.", imm);
    uint16_t imm16 = (uint16_t)raw_imm;

    uint8_t hw = 0;
    if (possible_shift != NULL) {
        terminate_execution(!(equals(possible_shift, "lsl")),
            "Incorrect shift type: %s. Can only use lsl in wide move.", possible_shift);

        char* shift_val_str = strtok_r(NULL, " ", &operands);
        terminate_execution(shift_val_str == NULL, "Missing shift amount for wide move\n");

        if (shift_val_str[0] == '#') {
            shift_val_str++; // ignore '#'
        }
        hw = parse_int(shift_val_str) / 16;
    }

    return sf << 31 | opc << 29 | 0b100101 << 23 | hw << 21 | imm16 << 5 | rd;
}

int32_t make_data_processing_arithmetic_instr(uint32_t opc, char* operands) {
    // this deals with both reg type and imm type
    char* rd_r = strtok_r(operands,   " ,", &operands);
    char* rn_r = strtok_r(NULL,   " ,", &operands);
    char* maybe_rm_r = strtok_r(NULL,   " ,", &operands);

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
    char* rd_r = strtok_r(operands,   " ,", &operands);
    char* rn_r = strtok_r(NULL,   " ,", &operands);
    char* rm_r = strtok_r(NULL,   " ,", &operands);
    //M = 0 and bit_24 =0 from spec
    return make_data_processing_reg_instr(opc, N, 0b0, 0b0, operands, rd_r, rn_r, rm_r);
}

int32_t make_b_instr(char* operands, symbol_table* table, uint32_t pc) {
    // Get simm26 from label in lookup table
    //FIX: convert to bytes, calculate relative distance from PC
    uint32_t simm26 = ((lookup(table, operands) -pc)/4 ) & mask_to_width(26);

    return 0b101 << 26 | simm26;
}

int32_t make_b_cond_instr(char* opcode, char* operands, symbol_table* table, uint32_t pc)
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
        terminate_execution(1, "ERROR: Invalid opcode in b.cond instruction: %s", opcode);
    }

    // Mask offset cleanly to exactly 19 bits to prevent bleeding into bit 24
    uint32_t simm19 = ((lookup(table, operands) - pc) / 4) & 0x7FFFF;

    return 0b10101 << 26 | simm19 << 5 | cond;
}

int32_t make_br_instr(char* operands) {
    uint32_t xn = get_valid_register(operands);
    // if (equals(operands, "xzr")) {
    //     xn = 0b11111;
    // } else {
    //     // operands + 1 points to the next character after the 'x', which is a decimal number
    //     xn = parse_int(operands + 1) & mask_to_width(5);
    // }

    return 0xD61F << 16 | xn << 5;
}

int32_t make_store(int L, int sf, int rt, char* operands)
{

    char *token1 = strtok(operands,   " ,");
    if (token1 == NULL || token1[0] != '[') {
        fprintf(stderr,"ERROR: Malformed addressing mode\n");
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
    int xn = parse_int(base_reg_str);


    // Check if the bracket closed only contained one register
    int bracket_closed_early = (strchr(token1, ']') != NULL);


    char *token2 = strtok(NULL,   " ,");

    if (bracket_closed_early) {
        if (token2 != NULL && token2[0] == '#') {
            // Post index mode
            int offset = parse_int(token2 + 1);
            int encoded_simm9 = offset & 0x1FF;
            return mk_sdt_prepost(sf, L, encoded_simm9, 0, xn, rt);
        } else {
            // Unsigned offset mode with 0 offset
            return mk_sdt_unsigned(sf, L, 0, xn, rt);
        }
    }
    else {
        if (token2 == NULL) {
            fprintf(stderr,"ERROR: Missing closing bracket\n");
            exit(1);
        }

        if (token2[0] == '#') {
            int offset = parse_int(token2 + 1);

            if (token2[strlen(token2) - 1] == '!') {
                // Pre indexed mode
                int encoded_simm9 = offset & 0x1FF;
                return mk_sdt_prepost(sf, L, encoded_simm9, 1, xn, rt);
            } else {
                // Unsigned mode offset
                int scale = (sf == 1) ? 8 : 4;

                if (offset % scale != 0) {
                    fprintf(stderr,"ERROR: Unsigned offset must be a multiple of %d\n", scale);
                    exit(1);
                }

                int encoded_imm12 = offset / scale;
                return mk_sdt_unsigned(sf, L, encoded_imm12, xn, rt);
            }
        }
        else if (token2[0] == 'x' ) {
            // Register offset mode
            int xm = parse_int(token2 + 1);
            return mk_sdt_reg_offset(sf, L, xm, xn, rt);
        }
    }
    return 0;
}

int32_t make_load(int sf, int rt, char* operands, symbol_table* table, uint32_t pc)
{
    fprintf(stderr,"operands: %s\n",operands);
    while (operands != NULL && *operands == ' ') {  // get rid of any extra whitespace
        operands++;
    }
    fprintf(stderr,"operands w/out spaces: %s\n",operands);

    if (*operands == '[')
    {
        return make_store(1, sf, rt, operands);
    }
    else
    {
        // LOAD literal case
        fprintf(stderr,"operands: %s\n",operands);
        char* load_ctx;
        char *token = strtok_r(operands, " ,\r\n", &load_ctx);
        //char *token = strtok(operands,   " ,");
        fprintf(stderr,"token: %s\n",token);
        if (token == NULL) {
            fprintf(stderr,"ERROR: Missing literal target\n");
            exit(1);
        }

        int address = 0;
        if (token[0] == '#')
        {
            address = parse_int(token + 1);
        }
        else if ((address = (int32_t)lookup(table, token)) != -1)
            ;
        else
        {
            fprintf(stderr,"ERROR: Invalid address in assembly instruction");
            exit(1);
        }
        int32_t byte_offset = address - (int32_t)pc;

        // Validate 4-byte alignment (lowest 2 bits must be 0)
        if (byte_offset % 4 != 0)
        {
            fprintf(stderr,"ERROR: Target address is not 4-byte aligned.\n");
            exit(1);
        }

        // Max positive byte offset: (2^18 - 1) * 4 = 1,048,572 bytes
        // Min negative byte offset: -(2^18) * 4   = -1,048,576 bytes
        if (byte_offset > 1048572 || byte_offset < -1048576)
        {
            fprintf(stderr,"ERROR: Literal target out of 1MB range (Offset: %d bytes)\n", byte_offset);
            exit(1);
        }

        // divide byte offset by 4
        int32_t encoded_simm19 = byte_offset / 4;

        // Mask to 19 bits to remove sign-extension bits if negative
        encoded_simm19 &= 0x7FFFF;

        return mk_load_literal(sf, encoded_simm19, rt);
    }

}

void make_compare_alias_operands(char** operands_ptr) {
    char buffer[50];
    char* orig = *operands_ptr;
    // operands[0] is 'x' or 'w', use same prefix for rzr
    snprintf(buffer, sizeof(buffer),"%czr %s", (orig)[0], orig);
    fprintf(stderr,"%s",*operands_ptr);
    *operands_ptr = strdup(buffer);
}

void make_move_alias_operands(char** operands_ptr) {
    char* rd_r = strtok_r(NULL,   " ,", operands_ptr);
    char buffer[50];
    // rd_r[0] is 'x' or 'w', use same prefix for rzr
    snprintf(buffer, sizeof(buffer),"%s %czr %s",rd_r, rd_r[0], *operands_ptr);
    *operands_ptr = strdup(buffer);
}

void make_multiply_alias_operands(char** operands_ptr) {
    // operands[0] is 'x' or 'w', use same prefix for rzr
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "%s %czr", *operands_ptr, (*operands_ptr)[0]);
    *operands_ptr = strdup(buffer);
}

int32_t parse_instruction(char* instruction, symbol_table* table, uint32_t pc) {

    // Separate opcode and operands by first space
    char* operands;
    char* opcode = strtok_r(instruction,   " ,", &operands);
    remove_spaces(&operands);

    // For instructions with multiple operands, extract each one with `strtok_r(NULL,   " ,", &operands);`
    // For the last operand (or instructions with only one), `operands` can be used directly.

    // Replace alias opcode and operands in place, then falls through to the right condition below
    if (equals(opcode, "cmp")) { // `cmp rn, <op2>` is alias of `subs rzr, rn, <op2>`
        opcode = "subs";
        make_compare_alias_operands(&operands);
    }
    else if (equals(opcode, "cmn")) { // `cmn rn, <op2>` is alias of `adds rzr, rn, <op2>`
        opcode = "adds";
        make_compare_alias_operands(&operands);
    }
    else if (equals(opcode, "neg")) { // `neg rd, <op2>` is alias of `sub rd, rzr, <op2>`
        opcode = "sub";
        make_move_alias_operands(&operands);
    }
    else if (equals(opcode, "negs")) { // `negs rd, <op2>` is alias of `subs rd, rzr, <op2>`
        opcode = "subs";
        make_move_alias_operands(&operands);
    }
    else if (equals(opcode, "tst")) { // `tst rn, <op2>` is alias of `ands rzr, rn, <op2>`
        opcode = "ands";
        make_compare_alias_operands(&operands);
    }
    else if (equals(opcode, "mvn")) { // `mvn rd, <op2>` is alias of `orn rd, rzr, <op2>`
        opcode = "orn";
        make_move_alias_operands(&operands);
    }
    else if (equals(opcode, "mov")) { // `mov rd, rm` is alias of `orr rd, rzr, rm`
        opcode = "orr";
        make_move_alias_operands(&operands);
    }
    else if (equals(opcode, "mul")) { // `mul rd, rn, rm` is alias of `madd rd, rn, rm, rzr`
        opcode = "madd";
        make_multiply_alias_operands(&operands);
    }
    else if (equals(opcode, "mneg")) { // `mneg rd, rn, rm` is alias of `msub rd, rn, rm, rzr`
        opcode = "msub";
        make_multiply_alias_operands(&operands);
    }

    // Data Processing
    if (equals(opcode, "add")) {
        // add rd, rn, <op2>
        //opc = 00
        return make_data_processing_arithmetic_instr(0b00,operands);
    }
    if (equals(opcode, "adds")) {
        // adds rd, rn, <op2>
        //opc = 01
        return make_data_processing_arithmetic_instr(0b01,operands);
    }
    if (equals(opcode, "sub")) {
        // sub rd, rn, <op2>
        //opc = 10
        return make_data_processing_arithmetic_instr(0b10,operands);
    }
    if (equals(opcode, "subs")) {
        // subs rd, rn, <op2>
        //opc = 11
        return make_data_processing_arithmetic_instr(0b11,operands);
    }
    if (equals(opcode, "and")) {
        //opc = 00, N = 0
        return make_reg_bit_logic_instr(0b00,0b0,operands);
    }
    if (equals(opcode, "ands")) {
        //opc = 11, N = 0
        return make_reg_bit_logic_instr(0b11,0b0,operands);
    }
    if (equals(opcode, "bic")) {
        //opc = 00, N = 1
        return make_reg_bit_logic_instr(0b00,0b1,operands);
    }
    if (equals(opcode, "bics")) {
        //opc = 11, N = 1
        return make_reg_bit_logic_instr(0b11,0b1,operands);
    }
    if (equals(opcode, "eor")) {
        //opc = 10, N = 0
        return make_reg_bit_logic_instr(0b10,0b0,operands);
    }
    if (equals(opcode, "orr")) {
        //opc = 01, N = 0
        return make_reg_bit_logic_instr(0b01,0b0,operands);
    }
    if (equals(opcode, "eon")) {
        //opc = 10, N = 1
        return make_reg_bit_logic_instr(0b10,0b1,operands);
    }
    if (equals(opcode, "orn")) {
        //opc = 01, N = 1
        return make_reg_bit_logic_instr(0b01,0b1,operands);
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
    if (equals(opcode, "madd")) {
        //format: madd rd, rn, rm, ra
        //for madd , x = 0,
        return make_reg_mul_intr(0,operands);
    }
    if (equals(opcode, "msub")) {
        //format: msub rd, rn, rm, ra
        //for msub , x = 1,
        return make_reg_mul_intr(1,operands);
    }
    if (equals(opcode, "b")) {
        return make_b_instr(operands, table,pc);
    }
    if (strncmp(opcode, "b.", 2) == 0) {
        // Conditional branch - check opcode starts with "b."
        return make_b_cond_instr(opcode, operands, table,pc);
    }
    if (equals(opcode, "br")) {
        return make_br_instr(operands);
    }
    if (equals(opcode, "str")) {
        getRtSF
        return make_store(0, sf, rt, operands);
    }
    if (equals(opcode, "ldr")) {
        getRtSF
        return make_load(sf, rt, operands, table, pc);
    }
    terminate_execution(1, "ERROR: Invalid opcode in assembly instruction: %s", opcode);
    return 0;
}