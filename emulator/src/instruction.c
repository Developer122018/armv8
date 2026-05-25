#include "../lib/instruction.h"
#include "../lib/machine.h"
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

int are_bits_set(uint32_t instruction, size_t n,...) {
    va_list args;
    va_start(args, n);
    for (int i = 0; i < n; i++) {
        uint bit_pos = va_arg(args,uint);
        if (bit_pos > 31) {
            return -1;
        }
        if (! (instruction >> bit_pos & 1)) {
            return 0;
        }
    }
    va_end(args);
    return 1;
}

enum op_group get_group(const int32_t instruction) {
    // Right shift 25 so bottom 4 bits are op group bits to match the mask.
    const uint32_t op0 = (int32_t)mask(OP_GROUP_MASK,instruction);
    if (are_bits_set(op0, 1,3) && !are_bits_set(op0, 2, 1,2)) {
        return DPI;
    }
    if (are_bits_set(op0, 2, 2,0) && !are_bits_set(op0,1,1)) {
        return DPR;
    }
    if (are_bits_set(op0, 1, 2) && !are_bits_set(op0,1,0)) {
        return LS;
    }
    if (are_bits_set(op0,2,1,3) && !are_bits_set(op0,1,2) ) {
        return BR;
    }
    return INVALID;
}

// Sign extend unsigned 32-bit integer to signed 64-bit integer
int64_t sign_ext(uint32_t num, int8_t num_bits) {
    int8_t to_shift = 64 - num_bits;
    return (int64_t)((uint64_t)num << to_shift) >> to_shift;
}

uint32_t mask(const enum mask_type mask_type, int32_t instruction) {
    // Choose most significant bit and least significant bits of masked region, using mask type
    // These are taken from the spec
    // Make sure msb >= lsb
    uint8_t msb = 0;
    uint8_t lsb = 0;
    switch (mask_type) {
        case OP_GROUP_MASK:
            msb=28, lsb = 25; break;
        // Data transfer:
        case DT_TYPE:
            msb = 31, lsb = 31; break;
        case DT_simm19:
            msb = 23; lsb = 5; break;
            // Branch:
        case B_TYPE:
            msb = 31; lsb = 30; break;
        case B_simm26:
            msb = 25; /*lsb = 0*/ break;
        case B_XN:
            msb = 9; lsb = 5; break;
        case B_COND:
            msb = 3; lsb = 0; break;
        case B_simm19:
            msb = 23; lsb = 5; break;
            // Data Processing Common
        case DP_sf:
            msb = 31; lsb =31; break;
        case DP_opc:
            msb = 30; lsb = 29; break;

            // Data Processing(registers)
        case DPR_rd:
            msb= 4; lsb = 0; break;
        case DPR_rn:
            msb = 9; lsb = 5; break;
        case DPR_rm:
            msb = 20;lsb = 16; break;
        case DPR_operand:
            msb = 15, lsb = 10; break;
        case DPR_opr:
            msb = 24, lsb = 21; break;
        case DPR_M:
            msb = 28, lsb = 28; break;
                //case: mul we are given the operand which is 6 bits
        case DPR_mul_x:
            msb = 5, lsb = 5; break;
        case DPR_mul_ra:
            msb = 3, lsb = 0; break;
        case DPR_shift:
            //here our argument is 4 bits
            msb = 2, lsb = 1;break;
    }

    uint8_t mask_width = msb - lsb + 1;
    // Generate mask with mask_width by setting bit above to 1, then subtracting 1
    uint32_t mask = (uint32_t)((1ull << (mask_width + 1)) - 1);

    // Shift right and mask
    return (instruction >> lsb) & mask;
}

void process_data_imm(struct machine* emulator, int32_t instruction) {
    // size_t
    //     rd = instruction & RD_MASK,
    //     sf = (instruction & SF_MASK_DP) ? 64 : 32, // I don't know if this bit is useful, but we'll see.
    //     opc = instruction & OPC_MASK,
    //     opi = instruction & OPI_MASK;

    // if (rd == 0b11111 && !arithmetic_with_cond_flags) rd = ZR;
}

void set_flags(struct machine* emulator, const int64_t last_value, const uint32_t sf) {
    emulator->pstate[ZERO] = last_value == 0;
    emulator->pstate[NEGATIVE] = sf == 32 ?(last_value & MSB_OF_REG_32)>>31: (last_value & MSB_OF_REG_64)>>63;
    emulator->pstate[CARRY] = 0;
    emulator->pstate[OVERFLOW] = 0;
}

uint32_t check_reg_is_zero(uint32_t reg){
    return reg == 0b11111? ZR : reg; // from spec if register value is 11111, then we are referring to the ZR
}

void register_mul(struct machine* emulator,
                            const uint32_t operand,
                            const uint32_t rd,
                            const uint32_t rn,
                            const uint32_t rm) {
    const uint32_t
        // can use operand instead directly changing values of our mask function for clarity?
        x = mask(DPR_mul_x,(int32_t)operand), //get first bit of operand as LSB
        ra = check_reg_is_zero(mask(DPR_mul_ra,(int32_t)operand)); // get remaining 5 bits of operand

    const uint64_t multiplication = (uint64_t)emulator->registers[rn] * (uint64_t)emulator->registers[rm];
    int64_t result  = x? emulator->registers[ra] - (int64_t)multiplication :
                        emulator->registers[ra] + (int64_t)multiplication;
    write_to_register(emulator,rd,result);
}


uint64_t shift(struct machine* emulator,
               const int32_t opr,const uint32_t shift_value,
               const uint32_t sf, const uint32_t rm) {

    const uint32_t
        lsb = opr & 1,
        msb =opr >> 3 & 1,
        //shift_op = mask(DPR_shift,opr);
        shift_op = opr >> 1 & 0b11;

    uint64_t shifted=0;
    const int is_32 = (sf == 32);
    const int64_t rm_value = emulator->registers[rm];

    if ((is_32 && shift_value >= 32) || (!is_32 && shift_value >= 64)) {
        printf("Invalid shift size %d for instruction size of %d \n", shift_value, sf);
        terminate_machine(emulator);
        exit(1);
    }

    //instructions of form 1xx1 are not valid
    if (lsb == 1 && msb == 1) {
        printf("Opr of form 1xx1 are not valid\n");
        terminate_machine(emulator);
        exit(1);
    }
    switch(shift_op) {
        case 0b00: // lsl
            shifted = is_32 ? (rm_value & BOTTOM_32) << shift_value: rm_value << shift_value;
            break;
        case 0b01: // lsr
            shifted = is_32 ?(rm_value & BOTTOM_32) >> shift_value: rm_value >> shift_value;
            break;
        case 0b10: { // asr
            uint64_t msb_sign_bit = is_32 ? (rm_value & MSB_OF_REG_32) >> 31:(rm_value & MSB_OF_REG_64) >> 63,
                    base = is_32 ? (rm_value & BOTTOM_32) : rm_value;
            if (msb_sign_bit) {
                uint64_t extension = ((1ULL << shift_value) - 1) <<(sf - shift_value); // generates mask of width needed consisitng of 1s
                shifted = (base >> shift_value) | extension;
            }
            break;
        }
        case 0b11:
            if (msb == 0b0) {
                // ror
                uint64_t base = is_32 ? (rm_value & BOTTOM_32) :rm_value;
                shifted = (base >> shift_value) | (base << (sf - shift_value));
            } else {
                printf("You cannot do a ROR for an arithmetic instruction\n");
                terminate_machine(emulator);
                exit(1);
            }
            break;
        default:
            printf("Invalid action taken for shifting in Data Processing (Register)\n");
            terminate_machine(emulator);
            exit(1);
    }

    if (is_32) shifted &= BOTTOM_32; // not sure if this is necessary

    // if msb is 1, it is arithmetic and no further things are to be done
    // if msb is 0 then we check where the LSB (N) is 1, in which case it is negated depending on mode
    if (msb == 0 && lsb == 1) {
        return is_32 ? (~shifted & BOTTOM_32) : ~shifted;
    }
    return shifted;
}

void register_bit_logic(struct machine* emulator, const uint32_t rm,
                        const uint32_t rn, const uint32_t rd,
                        const uint32_t opc, const int32_t opr,
                        const uint32_t operand, const uint32_t sf) {

    const int64_t
        op2 = (int64_t) shift(emulator,opr, operand, sf,rm),
        rn_value = emulator-> registers[rn];
    int64_t value;

    switch (opc) {
        case 0b00: // Rn & Op2
            value = rn_value & op2;
            break;
        case 0b01: // Rn | Op2
            value = rn_value | op2;
            break;
        case 0b10: // Rn ^ Op2
            value = rn_value ^ op2;
            break;
        case 0b11: // Rn & Op2
            value = rn_value & op2;
            set_flags(emulator, value, sf);
            break;
        default:
            printf("Invalid option for opc in instruction\n");
            terminate_machine(emulator);
            exit(1);
    }
    if (sf == 32) value &= BOTTOM_32; // ensures you are in the right mode
    write_to_register(emulator,rd,value);
}

void register_arithmetic(struct machine* emulator, const uint32_t rm, const uint32_t rn, const uint32_t rd,
                        const uint32_t opc, const int32_t opr, const uint32_t operand, const uint32_t sf) {

     const int64_t
        op2 = (int64_t)shift(emulator, opr, operand, sf, rm),
        rn_val =  emulator->registers[rn];
        //if first bit of opc is 0, we do +opc, else -opc
    int64_t res = rn_val + (opc & 0b10 ? -op2 : op2);

    if (sf == 32) res &= BOTTOM_32;  //set mode
    //if second bit of opc is 1, then we set flags
    if (opc & 1) set_flags(emulator, res, sf);
    write_to_register(emulator,rd,res);
}

void process_data_reg(struct machine* emulator, const int32_t instruction) {
    const size_t rd = check_reg_is_zero(mask(DPR_rd, instruction));

    const uint32_t
     rn  = check_reg_is_zero(mask(DPR_rn, instruction)),
     rm  = check_reg_is_zero(mask(DPR_rm, instruction)),
     sf  = mask(DP_sf, instruction) ? 64 : 32,
     opc = mask(DP_opc, instruction),
     M   = mask(DPR_M, instruction);

    const int32_t   //for masking purposes
    operand = (int32_t) mask(DPR_operand, instruction),
    opr     = (int32_t )mask(DPR_opr, instruction);

    if (!M && !are_bits_set(opr, 1, 3)) {                                     //opr of form 0xxx,  M = 0
        register_bit_logic(emulator, rm, rn, rd, opc, opr, operand, sf);
    }
    else if (M && opr == 0b1000){                                               //opr of form 1000, M = 1
        register_mul(emulator, operand, rd, rn, rm);
    }
    else if (!M && are_bits_set(opr, 1, 3) && !are_bits_set(opc, 1, 0)) {  // opr of form 1xx0, M = 0
        register_arithmetic(emulator, rm, rn, rd, opc, opr, operand, sf);
    }
    else {
        printf("Invalid values of M (%u) and Opr (%u)\n", M, opr);
        terminate_machine(emulator);
        exit(1);
    }
}

void transfer_data(struct machine* emulator, int32_t instruction) {
    uint32_t instr = (uint32_t)instruction;  // add this
    size_t type = mask(DT_TYPE, instr);
    size_t sf = (instr & SF_MASK_DT) ? 64 : 32;
    size_t rt = (instr & RT_MASK_DT);
    if (type == DT_LOAD_LITERAL)
    {
        // Extract simm19 by shifting to the right then using mask
        uint32_t simm19 = mask(DT_simm19, instr);

        // Sign extend to 64-bit signed integer
        int64_t offset = sign_ext(simm19, 19);

        // calculate target address: PC + (simm19*4)
        uint64_t target_address = emulator->registers[PC] + (offset * 4);

        // Make sure we are not accessing memory that doesnt exist
        uint32_t bytes_to_read = (sf == 64) ? 8:4;
        if (target_address + bytes_to_read > MEM_SIZE)
        {
            printf("ERROR: Trying to access out of bounds memory");
            terminate_machine(emulator);
            exit(1);
        }

        // ignore any attempt to load into ZR
        if (rt != ZR)
        {
            if (sf == 32)
            {
                // 32 bit mode: Only load 4 bytes from memory but zero out register first
                emulator->registers[rt] = 0;
            }
            // Load data from memory into registers
            memcpy(&emulator->registers[rt], &emulator->memory[target_address], bytes_to_read);
        }
    }
    else if (type == DT_SINGLE_DATA_TRANSFER)
    {
        uint32_t xn = (instr >> 5) & RT_MASK_DT;
        uint32_t is_unsigned = instr & U_MASK_DT;
        uint32_t is_reg_offset = instr & BIT21_MASK;
        uint32_t is_load = instr & L_MASK_DT; // 1 = Load, 0 = Store

        uint64_t target_address = 0;
        uint32_t bytes_to_transfer = (sf == 64) ? 8 : 4;

        if (is_unsigned)
        {
            // extract offset and add it to the target register
            uint32_t imm12 = (instr & imm12_MASK_DT) >> 10;
            uint64_t uoffset = (sf == 64) ? ((uint64_t)imm12 * 8) : ((uint64_t)imm12 * 4);
            target_address = emulator->registers[xn] + uoffset;
        }
        else if (is_reg_offset)
        {
            // extract xm and add the values of xma nd rt
            uint32_t xm = (instr>>16) & RT_MASK_DT;
            target_address = emulator->registers[xn] + emulator->registers[xm];
        }
        else
        {
            // extract I and simm9, remember to sign extend simm9
            uint32_t I = (instr >> 11) & 1;
            uint32_t imm9 = (instr & imm9_MASK_DT) >> 12;
            int64_t simm9 = sign_ext(imm9, 9);

            if (I)
            {
                // Pre-indexed
                target_address = emulator->registers[xn] + simm9;
                if (xn != ZR)
                {
                    // update out target register
                    emulator->registers[xn] = target_address;
                }
            }
            else
            {
                // Post-indexed
                target_address = emulator->registers[xn];
                if (xn != ZR)
                {
                    // update our target register
                    emulator->registers[xn] = emulator->registers[xn] + simm9;
                }
            }
        }

        // Make sure we are not accessing memory that doesnt exist
        if (target_address + bytes_to_transfer > MEM_SIZE) {
            printf("ERROR: Trying to access out of bounds memory\n");
            terminate_machine(emulator);
            exit(1);
        }

        if (is_load && rt != ZR)
        {
            // load operation, reads from memory and stores in rt
            if (sf == 32)
            {
                // set rt to 0 before copying in 32 bit mode
                emulator->registers[rt] = 0;
            }
            memcpy(&emulator->registers[rt], &emulator->memory[target_address], bytes_to_transfer);
        }
        else
        {
            // store operation, reads from rt and stores in memory
            memcpy(&emulator->memory[target_address], &emulator->registers[rt], bytes_to_transfer);
        }
    }
}

void branch(struct machine* emulator, int32_t instruction) {
    uint32_t instr = (uint32_t)instruction;
    size_t type = mask(B_TYPE, instr);
    if (type == B_UNCONDITIONAL) {
        // Extract simm26 from instruction using mask
        uint32_t simm26 = mask(B_simm26, instr);

        // Calculate offset as sign-ext(simm26 * 4)
        int64_t pc_offset = sign_ext(simm26 << 2, 28);

        // Apply PC offset
        emulator->registers[PC] += pc_offset;

    } else if (type == B_REGISTER) {
        // Extract xn (register containing address to jump to) using mask
        uint32_t xn = mask(B_XN, instr);

        // Ignore case when xn is zero register, encoded by 11111
        if (xn != 0b11111) {
            // Jump to address stored in xn
            emulator->registers[PC] = emulator->registers[xn];
        }

    } else if (type == B_CONDITIONAL) {
        // Extract condition code (cond) from instruction using mask
        uint32_t cond = mask(B_COND, instr);

        // Extract condition from cond
        uint8_t condition = 0;
        switch (cond) {
            case 0b0000:
                condition = (Z == 1); break;
            case 0b0001:
                condition = (Z == 0); break;
            case 0b1010:
                condition = (N == 1); break;
            case 0b1011:
                condition = (N != 1); break;
            case 0b1100:
                condition = (Z == 0 && N == V); break;
            case 0b1101:
                condition = !(Z == 0 && N == V); break;
            case 0b1110:
                condition = 1; break;
            default:
                printf("ERROR: Invalid condition in branch instruction");
                terminate_machine(emulator);
                exit(1);
        }

        // Apply PC offset if PSTATE satisfies the condition
        if (condition) {
            // Extract simm19 from instruction using mask
            uint32_t simm19 = mask(B_simm19, instr);

            // Calculate offset as sign-ext(simm19 * 4)
            int64_t pc_offset = sign_ext(simm19 << 2, 21);

            // Apply PC offset
            emulator->registers[PC] += pc_offset;
        }

    } else {
        // Bits 31 and 30 = 10, doesn't occur in any branch
        printf("ERROR: Invalid branch type");
        terminate_machine(emulator);
        exit(1);
    }
}
