#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "./lib/machine.h"

#define INSTRUCTION_SIZE 4

int main(int argc, char* argv[]) {
    assert((argc == 2 || argc == 3) && "Wrong number of arguments. Use: './emulate <file_in> [<file_out>]'\n");


    FILE* file_out;
    if (argc > 2) {
        file_out = fopen(argv[2], "w");
    } else {
        file_out = stdout;
    }

    struct machine emulator = init_machine(file_out);

    FILE* file_in = fopen(argv[1], "rb");
    if (file_in == NULL) {
        printf("Input file does not exist.\n");
        terminate_machine(&emulator);
        exit(1);
    }
    fread(emulator.memory, 1, MEM_SIZE, file_in); // Reads up to MEM_SIZE instruction bytes.
    fclose(file_in);

    while (1) {
        int64_t address = emulator.registers[PC];
        if (address == TERMINATE) {
            break;
        } else if (address > MEM_SIZE) {
            printf("Attempted to execute instruction out of memory bounds.\n");
            terminate_machine(&emulator);
            exit(1);
        } else {
            uint32_t instruction =
                (uint32_t) emulator.memory[emulator.registers[PC]]
                | ((uint32_t) emulator.memory[emulator.registers[PC] + 1] << 8)
                | ((uint32_t) emulator.memory[emulator.registers[PC] + 2] << 16)
                | ((uint32_t) emulator.memory[emulator.registers[PC] + 3] << 24);
            increment_pc(&emulator);
            execute(&emulator, instruction);
        }
    }

    terminate_machine(&emulator); // Depending on how the output is required, we may need to pass file_out here..
    // write output

    fclose(file_out);

    return 0;
}
