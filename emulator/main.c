#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "./lib/machine.h"
#include "./lib/instruction.h"

#define INSTRUCTION_SIZE 4

// int main(int argc, char* argv[]) {
//     assert((argc == 2 || argc == 3) && "Wrong number of arguments. Use: './emulate <file_in> [<file_out>]'\n");
//
//     struct machine emulator = init_machine();
//
//     FILE* file_in = fopen(argv[1], "rb");
//     if (file_in == NULL) {
//         printf("Input file does not exist.\n");
//         terminate_machine(&emulator, stdout);;
//         exit(1);
//     }
//     fread(emulator.memory, 1, MEM_SIZE, file_in); // Reads up to MEM_SIZE instruction bytes.
//     fclose(file_in);
//
//     while (1) {
//         int64_t address = emulator.registers[PC];
//         if (address == TERMINATE) {
//             break;
//         } else if (address > MEM_SIZE) {
//             printf("Attempted to execute instruction out of memory bounds.\n");
//             terminate_machine(&emulator, stdout);;
//             exit(1);
//         } else {
//             uint32_t instruction =
//                 (uint32_t) emulator.memory[emulator.registers[PC]]
//                 | ((uint32_t) emulator.memory[emulator.registers[PC] + 1] << 8)
//                 | ((uint32_t) emulator.memory[emulator.registers[PC] + 2] << 16)
//                 | ((uint32_t) emulator.memory[emulator.registers[PC] + 3] << 24);
//             increment_pc(&emulator);
//             execute(&emulator, instruction);
//         }
//     }
//
//     FILE* file_out;
//     if (argc > 2) {
//         file_out = fopen(argv[2], "w");
//     } else {
//         file_out = stdout;
//     }
//
//     terminate_machine(&emulator, file_out);; // Depending on how the output is required, we may need to pass file_out here.
//     fclose(file_out);
//
//     return 0;
// }


int main(int argc, char* argv[]) {
    assert((argc == 2 || argc == 3) && "Wrong number of arguments. Use: './emulate <file_in> [<file_out>]'\n");

    struct machine emulator = init_machine();

    FILE* file_in = fopen(argv[1], "rb");
    if (file_in == NULL) {
        printf("Input file does not exist.\n");
        terminate_machine(&emulator, stdout);;
        exit(1);
    }

    fread(emulator.memory, 1, MEM_SIZE, file_in); // Reads up to MEM_SIZE instruction bytes.
    fclose(file_in);

while (1) {
        int64_t address = emulator.registers[PC];
        if (address == TERMINATE) {
            break;
        } else if (address >= MEM_SIZE) {
            printf("Attempted to execute instruction out of memory bounds.\n");
            terminate_machine(&emulator, stdout);
            exit(1);
        } else {
            uint32_t instruction =
                (uint32_t) emulator.memory[emulator.registers[PC]]
                | ((uint32_t) emulator.memory[emulator.registers[PC] + 1] << 8)
                | ((uint32_t) emulator.memory[emulator.registers[PC] + 2] << 16)
                | ((uint32_t) emulator.memory[emulator.registers[PC] + 3] << 24);

            // Save the PC before executing to see if a branch overrides it
            int64_t pc_before_execution = emulator.registers[PC];

            // Execute the instruction exactly once
            execute(&emulator, instruction);

            // Now that execution finished, let's peek at the instruction we just ran.
            // If it was 0, or if we have now advanced to a trailing 0 space,
            // stop IMMEDIATELY so the PC stays exactly at this instruction's address!
            if (instruction == 0) {
                break;
            }

            // Only advance PC by 4 if the instruction didn't perform a branch/jump
            if (emulator.registers[PC] == pc_before_execution) {
                int64_t next_pc = emulator.registers[PC] + INSTRUCTION_SIZE;
                if (next_pc < MEM_SIZE) {
                    uint32_t next_instruction =
                        (uint32_t) emulator.memory[next_pc]
                        | ((uint32_t) emulator.memory[next_pc + 1] << 8)
                        | ((uint32_t) emulator.memory[next_pc + 2] << 16)
                        | ((uint32_t) emulator.memory[next_pc + 3] << 24);

                    // HALT if next instruction space is empty OR contains raw unmappable data blocks
                    if (next_instruction == 0 || get_group(next_instruction) == INVALID) {
                        break;
                    }
                }

                increment_pc(&emulator);
            }
        }
    }

    FILE* file_out;
    if (argc > 2) {
        file_out = fopen(argv[2], "w");
    } else {
        file_out = stdout;
    }

    terminate_machine(&emulator, file_out);
    fclose(file_out);

    return 0;
}
