#include "../lib/instruction.h"

#include <assert.h>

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

// enum op_group get_group(const int32_t instruction) {
//     // Right shift 25 so bottom 4 bits are op group bits to match the mask.
//     const uint32_t op0 = (int32_t)mask(OP_GROUP_MASK,instruction);
//     if (are_bits_set(op0, 1,3) && !are_bits_set(op0, 2, 1,2)) {
//         return DPI;
//     }
//     if (are_bits_set(op0, 2, 2,0) && !are_bits_set(op0,1,1)) {
//         return DPR;
//     }
//     if (are_bits_set(op0, 1, 2) && !are_bits_set(op0,1,0)) {
//         return LS;
//     }
//     if (are_bits_set(op0,2,1,3) && !are_bits_set(op0,1,2) ) {
//         return BR;
//     }
//     return INVALID;
// }

// The above wasnt working so i just decided to make it explicit and it started working
enum op_group get_group(int32_t instruction) {
    // Isolate bits 28 to 25
    uint32_t op0 = (instruction >> 25) & 0xF;

    // ARM64 Instruction decoding table bit routes
    if ((op0 & 0b1110) == 0b1000) {      // x100
        return DPI;
    } else if ((op0 & 0b1110) == 0b1010) { // x101
        return BR;
    } else if ((op0 & 0b0101) == 0b0100) { // 0x0x or 1x0x depending on type
        return LS;
    } else if ((op0 & 0b0111) == 0b0101) { // x101
        return DPR;
    }

    return INVALID;
}


// Sign extend unsigned 32-bit integer to signed 64-bit integer
int64_t sign_ext(uint32_t num, int8_t num_bits) {
    // Catch incorrectly written call
    assert(num_bits >= 0 && num_bits <= 32);

    int8_t to_shift = 64 - num_bits;
    return (int64_t)((uint64_t)num << to_shift) >> to_shift;
}

uint32_t mask(enum mask_type mask_type, int32_t instruction) {
    // Choose most significant bit and least significant bits of masked region, using mask type
    // These are taken from the spec
    // Make sure msb >= lsb
    uint8_t msb = 0;
    uint8_t lsb = 0;
    switch (mask_type) {
        case OP_GROUP_MASK:
            msb=28, lsb = 25; break;

        // Data processing immediate:
        case DPI_RD:
            msb = 4, lsb = 0; break;
        case DPI_SF:
            msb = 31, lsb = 31; break;
        case DPI_OPC:
            msb = 30, lsb = 29; break;
        case DPI_OPI:
            msb = 25, lsb = 23; break;
        case DPI_SH:
            msb = 22, lsb = 22; break;
        case DPI_IMM12:
            msb = 21, lsb = 10; break;
        case DPI_RN:
            msb = 9, lsb = 5; break;
        case DPI_HW:
            msb = 22, lsb = 21; break;
        case DPI_IMM16:
            msb = 20, lsb = 5; break;
        // Data transfer:
        case DT_TYPE:
            msb = 31, lsb = 31; break;
        case DT_simm19:
            msb = 23; lsb = 5; break;
        case DT_SF:
            msb = 30; lsb = 30; break;
        case DT_RT:
            msb = 4; lsb = 0; break;
        case DT_L:
            msb = 22; lsb = 22; break;
        case DT_U:
            msb = 24; lsb = 24; break;
        case DT_Bit21:
            msb = 21; lsb = 21; break;
        case DT_I:
            msb = 11; lsb = 11; break;
        case DT_simm9:
            msb = 20; lsb = 12; break;
        case DT_imm12:
            msb = 21; lsb = 10; break;
        case DT_XM:
            msb = 20; lsb = 16; break;
        case DT_XN:
            msb = 9; lsb = 5; break;
            // Branch:
        case B_TYPE:
            msb = 31; lsb = 30; break;
        case B_simm26:
            msb = 25; lsb = 0; break;
        case B_XN:
            msb = 9; lsb = 5; break;
        case B_COND:
            msb = 3; lsb = 0; break;
        case B_simm19:
            msb = 23; lsb = 5; break;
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
    uint32_t mask = (uint32_t) ((1ull << (mask_width)) - 1);

    // Shift right and mask
    return (instruction >> lsb) & mask;
}

// #define sized_imm_arithmetic(T, UT) \
//     T operand = read_from_register(emulator, mask(DPI_RN, instruction)), result; \
//     \
//     switch (opc) { \
//         case 0b00: \
//             result = operand + imm12; \
//             break; \
//         case 0b01: \
//             emulator->pstate[OVERFLOW] = __builtin_add_overflow(operand, imm12, &result); \
//             emulator->pstate[ZERO] = result == 0; \
//             emulator->pstate[NEGATIVE] = result < 0; \
//             emulator->pstate[CARRY] = __builtin_add_overflow((UT) operand, (UT) imm12, &result); \
//             break; \
//         case 0b10: \
//             result = operand - imm12; \
//             break; \
//         case 0b11: \
//             emulator->pstate[OVERFLOW] = __builtin_sub_overflow(operand, imm12, &result); \
//             emulator->pstate[ZERO] = result == 0; \
//             emulator->pstate[NEGATIVE] = result < 0; \
//             emulator->pstate[CARRY] = __builtin_sub_overflow((UT) operand, (UT) imm12, &result); \
//             break; \
//         default: \
//             printf("Internal masking error on DPI_SH!"); \
//             terminate_machine(emulator, stdout); \
//             exit(1); \
//     } \
//     \
//     write_to_register(emulator, rd, result)

//     T operand = read_from_register(emulator, mask(DPI_RN, instruction)), result; \
//     \
//     switch (opc) { \
//         case 0b00: \
//             result = operand + imm12; \
//             break; \
//         case 0b01: \
//             emulator->pstate[OVERFLOW] = __builtin_add_overflow(operand, imm12, &result); \
//             emulator->pstate[ZERO] = result == 0; \
//             emulator->pstate[NEGATIVE] = result < 0; \
//             emulator->pstate[CARRY] = __builtin_add_overflow((UT) operand, (UT) imm12, &result); \
//             break; \
//         case 0b10: \
//             result = operand - imm12; \
//             break; \
//         case 0b11: \
//             emulator->pstate[OVERFLOW] = __builtin_sub_overflow(operand, imm12, &result); \
//             emulator->pstate[ZERO] = result == 0; \
//             emulator->pstate[NEGATIVE] = result < 0; \
//             emulator->pstate[CARRY] = __builtin_sub_overflow((UT) operand, (UT) imm12, &result); \
//             break; \
//         default: \
//             printf("Internal masking error on DPI_SH!"); \
//             terminate_machine(emulator, stdout); \
//             exit(1); \
//     } \
//     \
//     write_to_register(emulator, rd, result)

/*
    FIXES (basically made it more explicit):
    Added explicit handling for 32-bit vs 64-bit modes via the sf flag.
    Fixed the NEGATIVE flag logic. instead of a simple 'less than 0' check,
        it now isolates bit 31 or bit 63 based on the execution size.
    Resolved a bug where the CARRY check's __builtin_add_overflow
        changed the actual 'result' variable. Introduced 'dummy_res' in case 0b01
        and switched to a direct unsigned comparison for subtraction in case 0b11.
*/

#define sized_imm_arithmetic(T, UT) \
    T operand = (T)read_from_register(emulator, mask(DPI_RN, instruction)); \
    T result = 0; \
    if (!sf) { \
        operand = (uint32_t)operand; \
    } \
    switch (opc) { \
        case 0b00: \
            result = operand + imm12; \
            break; \
        case 0b01: { \
            T dummy_res; \
            emulator->pstate[OVERFLOW] = __builtin_add_overflow(operand, imm12, &result); \
            emulator->pstate[ZERO] = (result == 0); \
            emulator->pstate[NEGATIVE] = (sf ? ((uint64_t)result >> 63) : ((uint32_t)result >> 31)) & 1; \
            emulator->pstate[CARRY] = __builtin_add_overflow((UT)operand, (UT)imm12, &dummy_res); \
            break; \
        } \
        case 0b10: \
            result = operand - imm12; \
            break; \
        case 0b11: \
            emulator->pstate[OVERFLOW] = __builtin_sub_overflow(operand, imm12, &result); \
            emulator->pstate[ZERO] = (result == 0); \
            emulator->pstate[NEGATIVE] = (sf ? ((uint64_t)result >> 63) : ((uint32_t)result >> 31)) & 1; \
            emulator->pstate[CARRY] = ((UT)operand >= (UT)imm12); \
            break; \
        default: \
            printf("Internal masking error on DPI_SH!"); \
            terminate_machine(emulator, stdout); \
            exit(1); \
    } \
    if (!sf) { \
        result = (uint64_t)(uint32_t)result; \
    } \
    if (!sf) { \
        /* Safely force a 64-bit zero-extension */ \
        write_to_register(emulator, rd, (uint64_t)(uint32_t)result); \
    } else { \
    write_to_register(emulator, rd, (uint64_t)result); \
}

void process_data_imm(struct machine* emulator, int32_t instruction) {
    int32_t
        rd = mask(DPI_RD, instruction),
        sf = mask(DPI_SF, instruction);

    // I am not too sure why this worked, but it seemed to prevent early termination
    // if (rd == ZR) {
    //     return;
    // }

    switch (mask(DPI_OPI, instruction)) {
        case 0b010: {
            int32_t
                imm12 = mask(DPI_IMM12, instruction),
                sh = mask(DPI_SH, instruction),
                opc = mask(DPI_OPC, instruction);

            if (sh) {
                imm12 <<= 12;
            }

            if (sf) {
                sized_imm_arithmetic(int64_t, uint64_t);
            } else {
                sized_imm_arithmetic(int32_t, uint32_t);
            }
            break;
        }
        case 0b101: {
            int64_t hw = mask(DPI_HW, instruction);

            if (hw >= 2 && !sf) {
                printf("Require hw <= 2 in 32 bit wide move!");
                terminate_machine(emulator, stdout);
                exit(1);
            }

            //int64_t shifted = mask(DPI_IMM16, instruction) << (hw * 16);

            // Cast the 16-bit mask to uint64_t before shifting
            uint64_t imm16 = (uint64_t)mask(DPI_IMM16, instruction);
            int64_t shifted = (int64_t)(imm16 << (hw * 16));

            // I made this more explicit by accounting for 32 bit mode and that seemed to wokr rk
            switch (mask(DPI_OPC, instruction)) {
                // case 0b00:
                //     write_to_register(emulator, rd, ~shifted);
                //     break;
                case 0b00: // MOVN (Move Wide with NOT)
                    if (!sf) {
                        // Truncate the 64-bit inversion down to 32 bits,
                        // which automatically forces the upper 32 bits to be 0
                        uint32_t truncated = (uint32_t)(~shifted);
                        write_to_register(emulator, rd, (uint64_t)truncated);
                    } else {
                        write_to_register(emulator, rd, ~shifted);
                    }
                    break;
                case 0b10:
                    write_to_register(emulator, rd, shifted);
                    break;
                // case 0b11: {
                //     int64_t keep = read_from_register(emulator, rd) & ~(0xFFFF << (hw * 16));
                //     if (!sf) {
                //         keep &= 0xFFFFFFFF; // Set top bits half to 0.
                //     }
                //     write_to_register(emulator, rd, keep | shifted);
                //     break;
                // }
                case 0b11: {
                    // Fix: Force 0xFFFF to be a 64-bit literal (0xFFFFULL)
                    uint64_t mask_window = 0xFFFFULL << (hw * 16);
                    int64_t keep = read_from_register(emulator, rd) & ~mask_window;

                    if (!sf) {
                        keep &= 0xFFFFFFFF; // Clear the upper 32 bits if working in 32-bit wide mode
                    }

                    write_to_register(emulator, rd, keep | shifted);
                    break;
                }
                default:
                    printf("Invalid DPI_OPC in wide move!");
                    terminate_machine(emulator, stdout);
                    exit(1);
            }
            break;
        }
        default:
            printf("Invalid OPI detected!");
            terminate_machine(emulator, stdout);
            exit(1);
    }
}

// Before, the carry and overflow were always 0, this is wrong we should be able to set both flags if needed
void set_flags(struct machine* emulator, const int64_t last_value, const uint32_t sf, uint8_t carry, uint8_t overflow) {
    emulator->pstate[ZERO] = (last_value == 0);
    emulator->pstate[NEGATIVE] = sf == 32 ? (last_value & MSB_OF_REG_32) >> 31 : (last_value & MSB_OF_REG_64) >> 63;
    emulator->pstate[CARRY] = carry;
    emulator->pstate[OVERFLOW] = overflow;
}

uint32_t check_reg_is_zero(uint32_t reg){
    return reg == 0b11111? ZR : reg; // from spec if register value is 11111, then we are referring to the ZR
}

// void register_mul(struct machine* emulator,
//                             const uint32_t operand,
//                             const uint32_t rd,
//                             const uint32_t rn,
//                             const uint32_t rm) {
//     const uint32_t
//         // can use operand instead directly changing values of our mask function for clarity?
//         x = mask(DPR_mul_x,(int32_t)operand), //get first bit of operand as LSB
//         ra = check_reg_is_zero(mask(DPR_mul_ra,(int32_t)operand)); // get remaining 5 bits of operand
//
//     const uint64_t multiplication = (uint64_t)emulator->registers[rn] * (uint64_t)emulator->registers[rm];
//     int64_t result  = x? emulator->registers[ra] - (int64_t)multiplication :
//                         emulator->registers[ra] + (int64_t)multiplication;
//     write_to_register(emulator,rd,result);
// }

// I was tired so i made this a bit more explicit, debugging the above was a bit too much for me.
// This function also takes in intstruction now to make it easier to identify the operand
void register_mul(struct machine* emulator,
                  const uint32_t instruction, // <-- Treat this as the full raw instruction
                  const uint32_t rd,
                  const uint32_t rn,
                  const uint32_t rm,
                  const uint32_t sf) {

    // Bit 15 is the 'X' bit (0 = MADD, 1 = MSUB)
    uint32_t x = (instruction >> 15) & 1;

    // Bits 14-10 is the Ra register allocation
    uint32_t ra_raw = (instruction >> 10) & 0x1F;
    uint32_t ra = check_reg_is_zero(ra_raw);

    int64_t result;

    if (sf == 32) {
        uint32_t rn_val = (uint32_t)emulator->registers[rn];
        uint32_t rm_val = (uint32_t)emulator->registers[rm];
        uint32_t ra_val = (uint32_t)emulator->registers[ra];
        uint32_t multiplication = rn_val * rm_val;

        uint32_t res_32 = x ? (ra_val - multiplication) : (ra_val + multiplication);
        result = (uint64_t)res_32;
    } else {
        uint64_t rn_val = (uint64_t)emulator->registers[rn];
        uint64_t rm_val = (uint64_t)emulator->registers[rm];
        uint64_t ra_val = (uint64_t)emulator->registers[ra];
        uint64_t multiplication = rn_val * rm_val;

        result = x ? (ra_val - multiplication) : (ra_val + multiplication);
    }

    write_to_register(emulator, rd, result);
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
        terminate_machine(emulator,stdout);
        exit(1);
    }

    //instructions of form 1xx1 are not valid
    if (lsb == 1 && msb == 1) {
        printf("Opr of form 1xx1 are not valid\n");
        terminate_machine(emulator,stdout);
        exit(1);
    }

    // Most of the fixes here are just variable type conversion,
    // probably a better way to do it, might be worth looking into
    switch(shift_op) {
        // case 0b00: // lsl
        //     shifted= is_32 ?(rm_value& BOTTOM_32) << shift_value : rm_value <<shift_value;
        //     break;
        // case 0b01: // lsr
        //     shifted = is_32 ?(rm_value& BOTTOM_32)>> shift_value: rm_value >> shift_value;
        //     break;
        case 0b00: // LSL (Logical Shift Left)
            shifted = is_32 ? ((uint32_t)rm_value) << shift_value
                        : ((uint64_t)rm_value) << shift_value;
            break;
        case 0b01: // LSR (Logical Shift Right)
            // Fix: Force unsigned shifts so right-shifting doesn't track signed bits
            shifted = is_32 ? ((uint32_t)rm_value) >> shift_value
                        : ((uint64_t)rm_value) >> shift_value;
            break;
        // case 0b10: { // asr
        //     uint64_t msb_sign_bit = is_32? (rm_value& MSB_OF_REG_32) >> 31:(rm_value & MSB_OF_REG_64) >> 63,
        //             base = is_32 ? rm_value & BOTTOM_32 : rm_value;
        //     if (msb_sign_bit) {
        //         uint64_t extension = ((1ULL << shift_value) - 1) <<(sf - shift_value); // generates mask of width needed consisitng of 1s
        //         shifted = (base >> shift_value) | extension;
        //     }
        //     break;
        // }
        case 0b10: { // asr
            uint64_t msb_sign_bit = is_32 ? (rm_value & MSB_OF_REG_32) >> 31 : (rm_value & MSB_OF_REG_64) >> 63,
                    base = is_32 ? rm_value & BOTTOM_32 : rm_value;
            if (msb_sign_bit) {
                uint64_t extension = ((1ULL << shift_value) - 1) << (sf - shift_value);
                shifted = (base >> shift_value) | extension;
            } else {
                // FIX: If it's positive, you still have to shift the bits right!
                shifted = base >> shift_value;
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
                terminate_machine(emulator,stdout);
                exit(1);
            }
            break;
        default:
            printf("Invalid action taken for shifting in Data Processing (Register)\n");
            terminate_machine(emulator,stdout);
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
            // cary and overflow are 0 in this case so that is reflected below
            set_flags(emulator, value, sf, 0, 0);
            break;
        default:
            printf("Invalid option for opc in instruction\n");
            terminate_machine(emulator,stdout);
            exit(1);
    }
    if (sf == 32) value &= BOTTOM_32; // ensures you are in the right mode
    write_to_register(emulator,rd,value);
}

// void register_arithmetic(struct machine* emulator, const uint32_t rm, const uint32_t rn, const uint32_t rd,
//                         const uint32_t opc, const int32_t opr, const uint32_t operand, const uint32_t sf) {
//
//      const int64_t
//         op2 = (int64_t)shift(emulator, opr, operand, sf, rm),
//         rn_val =  emulator->registers[rn];
//         //if first bit of opc is 0, we do +opc, else -opc
//     int64_t res = rn_val + (opc & 0b10 ? -op2 : op2);
//
//     if (sf == 32) res &= BOTTOM_32;  //set mode
//     //if second bit of opc is 1, then we set flags
//     if (opc & 1) set_flags(emulator, res, sf);
//     write_to_register(emulator,rd,res);
// }

// I was tired and debugging the logic above was beyond me so i made it more explicit so i could understand it
// If you see some way in which my simple version differs from the above then you can fix the top one
void register_arithmetic(struct machine* emulator, const uint32_t rm, const uint32_t rn, const uint32_t rd,
                        const uint32_t opc, const int32_t opr, const uint32_t operand, const uint32_t sf) {

    const int64_t op2 = (int64_t)shift(emulator, opr, operand, sf, rm);
    const int64_t rn_val = emulator->registers[rn];
    const int is_sub = (opc & 0b10) != 0;

    int64_t res;
    uint8_t carry = 0;
    uint8_t overflow = 0;

    if (sf == 32) {
        // Force strict 32-bit unsigned spaces
        uint32_t a = (uint32_t)rn_val;
        uint32_t b = (uint32_t)op2;
        uint32_t r;

        if (!is_sub) {
            r = a + b;
            carry = (r < a); // Unsigned carry wrapper
            overflow = ((a ^ r) & (b ^ r)) >> 31 & 1;
        } else {
            r = a - b;
            carry = (a >= b); // subtraction carry
            overflow = ((a ^ b) & (a ^ r)) >> 31 & 1;
        }
        res = (int64_t)(int32_t)r; // Sign-extend safely back to 64-bit
    } else {
        // Force strict 64-bit unsigned spaces
        uint64_t a = (uint64_t)rn_val;
        uint64_t b = (uint64_t)op2;
        uint64_t r;

        if (!is_sub) {
            r = a + b;
            carry = (r < a);
            overflow = ((a ^ r) & (b ^ r)) >> 63 & 1;
        } else {
            r = a - b;
            carry = (a >= b);
            overflow = ((a ^ b) & (a ^ r)) >> 63 & 1;
        }
        res = (int64_t)r;
    }

    if (sf == 32) res &= BOTTOM_32;  // Enforce mode size constraint

    if (opc & 1) {
        set_flags(emulator, res, sf, carry, overflow);
    }

    write_to_register(emulator, rd, res);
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
    opr     = (int32_t) mask(DPR_opr, instruction);

    // if (!M && !are_bits_set(opr, 1, 3)) {                                     //opr of form 0xxx,  M = 0
    //     register_bit_logic(emulator, rm, rn, rd, opc, opr, operand, sf);
    // }
    // else if (M && opr == 0b1000){                                               //opr of form 1000, M = 1
    //     register_mul(emulator, operand, rd, rn, rm);
    // }
    // else if (!M && are_bits_set(opr, 1, 3) && !are_bits_set(opc, 1, 0)) {  // opr of form 1xx0, M = 0
    //     register_arithmetic(emulator, rm, rn, rd, opc, opr, operand, sf);
    // }
    // else {
    //     printf("Invalid values of M (%u) and Opr (%u)\n", M, opr);
    //     terminate_machine(emulator,stdout);
    //     exit(1);
    // }

    // The last condition in the else if seemed to be too restricitive, so I removed the last condition.
    if (!M && !are_bits_set(opr, 1, 3)) {
        register_bit_logic(emulator, rm, rn, rd, opc, opr, operand, sf);
    }
    else if (M && opr == 0b1000){
        register_mul(emulator, (uint32_t)instruction, rd, rn, rm, sf); // <-- Pass full instruction here
    }
    else if (!M && are_bits_set(opr, 1, 3)) {
        register_arithmetic(emulator, rm, rn, rd, opc, opr, operand, sf);
    }
    else {
        printf("Invalid values of M (%u) and Opr (%u)\n", M, opr);
        terminate_machine(emulator,stdout);
        exit(1);
    }
}

void transfer_data(struct machine* emulator, int32_t instruction) {
    uint32_t instr = (uint32_t)instruction;
    size_t type = mask(DT_TYPE, instr);
    size_t sf = mask(DT_SF, instr)? 64 : 32;
    size_t rt = mask(DT_RT, instr);
    if (type == DT_LOAD_LITERAL)
    {
        // Extract simm19 by shifting to the right then using mask
        uint32_t simm19 = mask(DT_simm19, instr);

        // Sign extend to 64-bit signed integer
        int64_t offset = sign_ext(simm19, 19);

        // calculate target address: PC + (simm19*4)
        uint64_t target_address = emulator->registers[PC] + (offset * 4);

        // Make sure we are not accessing memory that doesnt exist
        uint32_t bytes_to_read = (sf == 64) ? 8 : 4;
        if (target_address + bytes_to_read > MEM_SIZE)
        {
            printf("ERROR: Trying to access out of bounds memory");
            terminate_machine(emulator, stdout);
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
        uint32_t xn = mask(DT_XN, instr);
        uint32_t is_unsigned = mask(DT_U, instr);
        uint32_t is_reg_offset = mask(DT_Bit21, instr);
        uint32_t is_load = mask(DT_L, instr); // 1 = Load, 0 = Store

        uint64_t target_address = 0;
        uint32_t bytes_to_transfer = (sf == 64) ? 8 : 4;

        if (is_unsigned)
        {
            // extract offset and add it to the target register
            uint32_t imm12 = mask(DT_imm12, instr);
            uint64_t uoffset = (sf == 64) ? ((uint64_t)imm12 * 8) : ((uint64_t)imm12 * 4);
            target_address = emulator->registers[xn] + uoffset;
        }
        else if (is_reg_offset)
        {
            // extract xm and add the values of xma nd rt
            uint32_t xm = mask(DT_XM, instr);
            target_address = emulator->registers[xn] + emulator->registers[xm];
        }
        else
        {
            // extract I and simm9, remember to sign extend simm9
            uint32_t I = (instr >> 11) & 1;
            uint32_t imm9 = mask(DT_simm9, instr) ;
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
            terminate_machine(emulator, stdout);
            exit(1);
        }

        if (is_load)
        {
            // load operation, reads from memory and stores in rt
            if (rt != ZR)
            {
                if (sf == 32)
                {
                    // set rt to 0 for 32 bit mode
                    emulator->registers[rt] = 0;
                }
                memcpy(&emulator->registers[rt], &emulator->memory[target_address], bytes_to_transfer);
            }
        }
        else
        {
            // store operation, reads from rt and stores in memory
            if (rt == ZR)
            {
                uint64_t zero = 0;
                memcpy(&emulator->memory[target_address], &zero, bytes_to_transfer);
            }
            else
            {
                memcpy(&emulator->memory[target_address], &emulator->registers[rt], bytes_to_transfer);
            }
        }
    }
}

void branch(struct machine* emulator, int32_t instruction) {
    uint32_t instr = (uint32_t)instruction;
    size_t type = mask(B_TYPE, instr);
    if (type == B_UNCONDITIONAL) {
        // Extract simm26 from instruction using mask
        uint32_t simm26 = mask(B_simm26, instr);

        // Calculate offset as sign-ext(simm26) * 4
        int64_t pc_offset = sign_ext(simm26, 26) * 4;

        // Apply PC offset
        emulator->registers[PC] += pc_offset;

    } else if (type == B_REGISTER) {
        // Extract xn (register containing address to jump to) using mask
        uint32_t xn = mask(B_XN, instr);

        // Ignore case when xn is zero register
        if (xn != ZR) {
            // Jump to address stored in xn
            emulator->registers[PC] = emulator->registers[xn];
        }

    } else if (type == B_CONDITIONAL) {
        // Extract condition code (cond) from instruction using mask
        uint32_t cond = mask(B_COND, instr);

        // // Extract condition from cond
        // uint8_t condition = 0;
        // switch (cond) {
        //     case 0b0000:
        //         condition = emulator->pstate[ZERO];
        //         break;
        //     case 0b0001:
        //         condition = !emulator->pstate[ZERO];
        //         break;
        //     case 0b1010:
        //         condition = emulator->pstate[NEGATIVE];
        //         break;
        //     case 0b1011:
        //         condition = !emulator->pstate[NEGATIVE];
        //         break;
        //     case 0b1100:
        //         condition = (!emulator->pstate[ZERO] && emulator->pstate[NEGATIVE] == emulator->pstate[OVERFLOW]);
        //         break;
        //     case 0b1101:
        //         condition = !(!emulator->pstate[ZERO] && emulator->pstate[NEGATIVE] == emulator->pstate[OVERFLOW]);
        //         break;
        //     case 0b1110:
        //         condition = 1;
        //         break;
        //     default:
        //         printf("ERROR: Invalid condition in branch instruction");
        //         terminate_machine(emulator, stdout);
        //         exit(1);
        // }

        // Extract condition from cond
        // A few changes to some branches indicated by the comments, also made it more explicit but this can be reverted
        uint8_t condition = 0;
        switch (cond) {
        case 0b0000: // EQ: Z == 1
            condition = (emulator->pstate[ZERO] == 1);
            break;
        case 0b0001: // NE: Z == 0
            condition = (emulator->pstate[ZERO] == 0);
            break;
        case 0b1010: // GE: N == V
            condition = (emulator->pstate[NEGATIVE] == emulator->pstate[OVERFLOW]);
            break;
        case 0b1011: // LT: N != V
            condition = (emulator->pstate[NEGATIVE] != emulator->pstate[OVERFLOW]);
            break;
        case 0b1100: // GT: Z == 0 && N == V
            condition = (emulator->pstate[ZERO] == 0 && emulator->pstate[NEGATIVE] == emulator->pstate[OVERFLOW]);
            break;
        case 0b1101: // LE: !(Z == 0 && N == V)
            condition = !(emulator->pstate[ZERO] == 0 && emulator->pstate[NEGATIVE] == emulator->pstate[OVERFLOW]);
            break;
        case 0b1110: // AL: always
            condition = 1;
            break;
        default:
            printf("ERROR: Invalid condition in branch instruction");
            terminate_machine(emulator, stdout);
            exit(1);
        }

        // Apply PC offset if PSTATE satisfies the condition
        if (condition) {
            // Extract simm19 from instruction using mask
            uint32_t simm19 = mask(B_simm19, instr);

            // Calculate offset as sign-ext(simm19) * 4
            int64_t pc_offset = sign_ext(simm19, 19) * 4;

            // Apply PC offset
            emulator->registers[PC] += pc_offset;
        }

    } else {
        // Bits 31 and 30 = 10, doesn't occur in any branch
        printf("ERROR: Invalid branch type");
        terminate_machine(emulator, stdout);
        exit(1);
    }
}
