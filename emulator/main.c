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

    // Ignore this for now: this reads every instruction from the binary file, which we'll then
    // allocate on the heap and go through for the program (by the way this allocation may just
    // be copying the entire file to emulator memory since the first instruction goes at address
    // 0, in which case we don't even need to read from the file in 4 byte chunks).
    //
    // char instruction[INSTRUCTION_SIZE];
    // while (fread(instruction, 1, INSTRUCTION_SIZE, file_in)) {
    //     // fputs(instruction, file_out);
    // }

    terminate_machine(&emulator, NULL); // Depending on how the output is required, we may need to pass file_out here...

    fclose(file_in);
    fclose(file_out);

    return 0;
}
