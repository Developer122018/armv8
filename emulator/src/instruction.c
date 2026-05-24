#include "../lib/instruction.h"
#include "../lib/machine.h"
#include <stddef.h>
#include <stdint.h>

enum op_group get_group(int32_t instruction) {
    // Right shift 25 so bottom 4 bits are op group bits to match the mask.
    switch ((instruction >> 25) & OP_GROUP_MASK) {
        case 0b1000:
        case 0b1001:
            return DPI;
        case 0b0101:
        case 0b1101:
            return DPR;
        case 0b0100:
        case 0b0110:
        case 0b1100:
        case 0b1110:
            return LS;
        case 0b1010:
        case 0b1011:
            return BR;
        default:
            return INVALID;
    }
}

void process_data_imm(struct machine* emulator, int32_t instruction) {
    // size_t
    //     rd = instruction & RD_MASK,
    //     sf = (instruction & SF_MASK_DP) ? 64 : 32, // I don't know if this bit is useful, but we'll see.
    //     opc = instruction & OPC_MASK,
    //     opi = instruction & OPI_MASK;

    // if (rd == 0b11111 && !arithmetic_with_cond_flags) rd = ZR;
}

void process_data_reg(struct machine* emulator, int32_t instruction) {

}

void transfer_data(struct machine* emulator, int32_t instruction) {
    uint32_t instr = (uint32_t)instruction;  // add this
    size_t type = instr & DT_TYPE_MASK;
    size_t sf = (instr & SF_MASK_DT) ? 64 : 32;
    size_t rt = (instr & RT_MASK_DT);
    if (type == LOAD_LITERAL)
    {
        // Extract simm19 by shifting to the right then using mask
        uint32_t simm19 = (instr >> 5) & simm19_MASK_DT;

        // Sign extend to 64-bit signed integer
        int64_t offset = (int64_t)((uint64_t)simm19 << 45) >> 45;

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
    else if (type == SINGLE_DATA_TRANSFER)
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
            uint64_t simm9 = (int64_t)((uint64_t)imm9 << 55) >> 55;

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

}
