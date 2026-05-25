#include <assert.h>
#include <stdio.h>

#include "./lib/machine.h"

#define INSTRUCTION_SIZE 4

int main(int argc, char* argv[]) {
    assert((argc == 2 || argc == 3) && "Wrong number of arguments. Use: './emulate <file_in> [<file_out>]'\n");

    FILE* file_in = fopen(argv[1], "rb");
    assert(file_in != NULL && "Input file does not exist.\n");
    FILE* file_out;
    if (argc > 2) {
        file_out = fopen(argv[2], "w");
    } else {
        file_out = stdout;
    }

    struct machine emulator = init_machine();

    // load input file into emulator memory
    size_t bytes_read = fread(emulator.memory, 1, MEM_SIZE, file_in);

    // close input file now, we are done with it
    fclose(file_in);

    while (emulator.registers[PC] < (int64_t)bytes_read) {
        int64_t current_pc = emulator.registers[PC];

        // fetch the 32 bit instruction at PC
        int32_t instruction;
        memcpy(&instruction, &emulator.memory[current_pc], sizeof(int32_t));

        // Check for the HALT instruction before executing
        if (instruction == TERMINATE) {
            // Increment PC to account for fetching this instruction,
            increment_pc(&emulator);
            break;
        }

        // execute the instruction
        execute(&emulator, instruction);

        // If a branch executed, the PC value changed. If it didn't change, we step ahead 4 bytes.
        if (emulator.registers[PC] == current_pc) {
            increment_pc(&emulator);
        }
    }

    // Ignore this for now: this reads every instruction from the binary file, which we'll then
    // allocate on the heap and go through for the program (by the way this allocation may just
    // be copying the entire file to emulator memory since the first instruction goes at address
    // 0, in which case we don't even need to read from the file in 4 byte chunks).
    //
    // char instruction[INSTRUCTION_SIZE];
    // while (fread(instruction, 1, INSTRUCTION_SIZE, file_in)) {
    //     // fputs(instruction, file_out);
    // }

    terminate_machine(&emulator, file_out); // Depending on how the output is required, we may need to pass file_out here...

    return 0;
}
