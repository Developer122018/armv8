#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>

#define ZR 31
#define PC 32
// Stack pointer not modelled.
#define REGISTER_COUNT 33

#define ZERO 0
#define NEGATIVE 1
#define CARRY 2
#define OVERFLOW 3

#define Z (emulator->pstate[ZERO])
#define N (emulator->pstate[NEGATIVE])
#define C (emulator->pstate[CARRY])
#define V (emulator->pstate[OVERFLOW])

#define MEM_SIZE (2 * 1024 * 1024)
#define TERMINATE 0x8a000000

// Since we don't want to use ints as booleans.
enum flag_set {
    UNSET,
    SET,
};
// The four pstate flags.
typedef enum flag_set flags[4];

// The emulated machine containing registers and a pointer to its memory.
struct machine {
    int64_t registers[REGISTER_COUNT];
    flags pstate;
    char* memory;
};

// Create a machine with allocated memory and zeroed registers.
// Don't forget to terminate it later!
struct machine init_machine();

// Sets the `pstate` register to default values.
void reset_pstate(struct machine* emulator);

// Stop the emulator, printing the registers and non-zero memory addresses
// and freeing the 2 MB allocated memory. TODO the `printf`s may need to be
// replaced with writing to file_out (see `main.c`).
void terminate_machine(struct machine* emulator);

// Reads a specified register's value. Note that since the zero register's
// value can never be changed in `write_to_register` and it is initialised
// to 0, the zero register's requirement is satisfied.
int64_t read_from_register(struct machine* emulator, size_t index);

// Sets a register's value if it is not the zero register.
void write_to_register(struct machine* emulator, size_t index, int64_t value);

// Sets the pc to the next instruction.
void increment_pc(struct machine* emulator);

// Calls the relevant instruction processing function based
// on the instruction group (or terminating if invalid).
void execute(struct machine* emulator, int32_t instruction);
