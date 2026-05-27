#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include "../lib/parser.h"
#include <ctype.h>


void terminate_execution(int exit_cond,char* error_message,symbol_table* table) {
    // stops termination if our exit condition is true
    if (exit_cond) {
        printf("%s",error_message);
        deinit_symbol_table(table);
        exit(1);
    }
}

void remove_commas(char *string) {
    char *readptr = string;
    char *writeptr = string;

    while (*readptr) {
        if (*readptr != ',') {
            *writeptr++ = *readptr;  // you keep the value iff it isnt a ','
        }
        readptr++;
    }
    *writeptr = '\0';
}

int check_single_mode(symbol_table* table, int count, ...) {
    va_list args;
    va_start(args, count);
    int expected_type = -1;

    for (int i = 0; i < count; i++) {
        char *reg = va_arg(args, char*);
        int current_type = (reg[0] == 'x') ? 1 : ((reg[0] == 'w') ? 0 : -1);

        terminate_execution(current_type == -1, "Invalid register prefix", table);

        if (expected_type == -1) {
            expected_type = current_type;  // set to first type encountered
        } else {
            terminate_execution(current_type != expected_type,
                                "Cannot have more than a single mode for this instruction", table);
        }

        // ensure no more letters encountered after type
        char *ptr = reg + 1; // skip the type of register
        terminate_execution(*ptr == '\0', "Register missing index", table); // Ensure it's not just a singular letter
        while (*ptr != '\0') {
            // terminate if it is not a digit
            terminate_execution(!isdigit((unsigned char)*ptr), "Incorrectly formatted register", table);
            ptr++;
        }
    }
    va_end(args);
    terminate_execution(expected_type == -1, "No registers provided", table);
    return expected_type;
}

int32_t get_valid_register(symbol_table* table, char* reg) {
    // assume that the types are correct

    char * end;
    int32_t val = (int32_t)strtol(reg+1, &end, 10); // ignore the first character of the reg
    terminate_execution(end == reg+1 || *end != '\0', "Unable to parse register value",table);
    // for debugging purposes
    printf("%s corresponds to register %d\n", reg, val);
    terminate_execution(val>31 || val<0, "Register value should be between 31 and 0", table);
    return val;
}
