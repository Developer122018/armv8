#include "../lib/machine.h"
#include "../lib/instruction.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct machine init_machine() {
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

void terminate_machine(struct machine* emulator, FILE* output_stream) {
    assert(emulator->memory != NULL && "Double free of machine!");

    // Print the registers
    fprintf(output_stream, "\nRegisters :\n");
    for (size_t i = 0; i < REGISTER_COUNT - 2; i++) {
        // Pads the 64-bit int to 16 hex digits with leading zeros
        fprintf(output_stream, "X%02lu = %016lx\n", i, emulator->registers[i]);
    }

    // Print PC
    fprintf(output_stream, "PC = %016lx\n", emulator->registers[PC]);

    // Print PSTATE
    fprintf(
        output_stream,
        "PSTATE : %c%c%c%c\n",
        emulator->pstate[NEGATIVE] ? 'N' : '-',
        emulator->pstate[ZERO]     ? 'Z' : '-',
        emulator->pstate[CARRY]    ? 'C' : '-',
        emulator->pstate[OVERFLOW] ? 'V' : '-'
    );

    // Print non zero memory
    fprintf(output_stream, "Non-zero memory:\n");
    for (size_t i = 0; i < MEM_SIZE; i += 4) {
        uint32_t instruction_word;
        memcpy(&instruction_word, &emulator->memory[i], sizeof(uint32_t));

        if (instruction_word != 0) {
            // Tweaked format so memory is shown as FFF.. instead of 0xFFF..
            fprintf(output_stream, "0x%08lx : %08x\n", i, instruction_word);
        }
    }

    // Free the memory
    free(emulator->memory);
    emulator->memory = NULL;
    memset(emulator->registers, 0, sizeof(int64_t) * REGISTER_COUNT);
    reset_pstate(emulator);
}

int64_t read_from_register(struct machine* emulator, size_t index) {
    if (index >= REGISTER_COUNT) {
        terminate_machine(emulator, NULL);
        printf("Register index must be between 0 and 32!");
        exit(1);
    }

    return emulator->registers[index];
}

void write_to_register(struct machine* emulator, size_t index, int64_t value) {
    if (index >= REGISTER_COUNT) {
        terminate_machine(emulator, NULL);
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
            // In the case of an invalid instruction we terminate gracefully, because this is what the tests expect
            //printf("Invalid instruction received (undefined group): %d", instruction);
            terminate_machine(emulator, stdout);
            exit(0);
    }
}
