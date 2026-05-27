#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include "../lib/parser.h"
#include <ctype.h>


#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

void terminate_execution(int exit_cond, symbol_table* table, const char* error_format, ...) {
    if (exit_cond) {
        va_list args;
        va_start(args, error_format);

        // prints error message with nice formatting
        vfprintf(stderr, error_format, args);
        fprintf(stderr, "\n");

        va_end(args);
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

        terminate_execution(current_type == -1, table,"Invalid register prefix %s", reg[0]);

        if (expected_type == -1) {
            expected_type = current_type;  // set to first type encountered
        } else {
            terminate_execution(current_type != expected_type,table,
                                "Cannot have more than a single mode for this instruction");
        }

        // ensure no more letters encountered after type
        char *ptr = reg + 1; // skip the type of register
        terminate_execution(*ptr == '\0', table,"Register missing index in %s",reg); // Ensure it's not just a singular letter
        while (*ptr != '\0') {
            // terminate if it is not a digit
            terminate_execution(!isdigit((unsigned char)*ptr), table,"Incorrectly formatted register: %s",reg );
            ptr++;
        }
    }
    va_end(args);
    terminate_execution(expected_type == -1, table,"No registers provided");
    return expected_type;
}

int32_t get_valid_register(symbol_table* table, char* reg) {
    // assume that the types are correct

    char * end;
    int32_t val = (int32_t)strtol(reg+1, &end, 10); // ignore the first character of the reg
    terminate_execution(end == reg+1 || *end != '\0', table,"Unable to parse register value for %s\n", reg);
    // for debugging purposes
    //printf("%s corresponds to register %d\n", reg, val);
    terminate_execution(val>31 || val<0,table,
        "Register value should be between 31 and 0. For %s, we get value %d\n", reg,val);
    return val;
}
