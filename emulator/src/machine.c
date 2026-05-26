#include "../lib/machine.h"
#include "../lib/instruction.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct machine init_machine(FILE* file_out) {
    struct machine emulator;

    emulator.memory = calloc(MEM_SIZE, 1);
    assert(emulator.memory != NULL && "Could not allocate memory!");

    memset(emulator.registers, 0, sizeof(int64_t) * REGISTER_COUNT);
    reset_pstate(&emulator);

    return emulator;
}

void reset_pstate(struct machine* emulator) {
    emulator->pstate[ZERO] = SET;
    emulator->pstate[NEGATIVE] = UNSET;
    emulator->pstate[CARRY] = UNSET;
    emulator->pstate[OVERFLOW] = UNSET;
}

void terminate_machine(struct machine* emulator) {
    assert(emulator->memory != NULL && "Double free of machine!");

    printf("GENERAL PURPOSE REGISTERS:\n");
    for (size_t i = 0; i < REGISTER_COUNT - 3; i++) {
        printf("R%lu: 0x%ld\n", i, emulator->registers[i]);
    }
    printf("\nSPECIAL REGISTERS:\n");
    printf("ZR: 0x%ld\n", emulator->registers[ZR]);
    printf("PC: 0x%ld\n", emulator->registers[PC]);
    printf(
        "PSTATE: zero %d, negative %d, carry %d, overflow %d\n",
        emulator->pstate[ZERO],
        emulator->pstate[NEGATIVE],
        emulator->pstate[CARRY],
        emulator->pstate[OVERFLOW]
    );
    printf("\nNON-ZERO MEMORY LOCATIONS:\n");
    for (size_t i = 0; i < MEM_SIZE; i++) {
        if (emulator->memory[i] != 0) {
            printf("Byte %lu: %#04x\n", i, emulator->memory[i]);
        }
    }

    free(emulator->memory);
    emulator->memory = NULL;
    memset(emulator->registers, 0, sizeof(int64_t) * REGISTER_COUNT);
    fclose(emulator->file_out);
    reset_pstate(emulator);
}

int64_t read_from_register(struct machine* emulator, size_t index) {
    if (index >= REGISTER_COUNT) {
        terminate_machine(emulator);
        printf("Register index must be between 0 and 32!");
        exit(1);
    }

    return emulator->registers[index];
}

void write_to_register(struct machine* emulator, size_t index, int64_t value) {
    if (index >= REGISTER_COUNT) {
        terminate_machine(emulator);
        printf("Register index must be between 0 and 32!");
        exit(1);
    }

    if (index == ZR) {
        return;
    }

    emulator->registers[index] = value;
}

void increment_pc(struct machine* emulator) {
    emulator->registers[PC] += 4;
}

void execute(struct machine* emulator, int32_t instruction) {
    switch (get_group(instruction)) {
        case DPI:
            process_data_imm(emulator, instruction);
            break;
        case DPR:
            process_data_reg(emulator, instruction);
            break;
        case LS:
            transfer_data(emulator, instruction);
            break;
        case BR:
            branch(emulator, instruction);
            break;
        case INVALID:
            printf("Invalid instruction received (undefined group): %d", instruction);
            terminate_machine(emulator);
            exit(1);
    }
}
