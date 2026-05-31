#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include "../lib/parser.h"
#include <ctype.h>
#include <string.h>

int32_t parse_int(char* integer) {
    return strtol(integer, NULL, 0); // Base 0 detects hexadecimal (prefix "0x") or decimal (no prefix)
}

uint32_t mask_to_width(uint8_t width) {
    // Generate mask with mask_width by setting bit above to 1, then subtracting 1
    return (uint32_t) ((1ull << (width + 1)) - 1);
}

void terminate_execution(int exit_cond, const char* error_format, ...) {
    if (exit_cond) {
        va_list args;
        va_start(args, error_format);

        // prints error message with nice formatting
        vfprintf(stderr, error_format, args);
        fprintf(stderr, "\n");
        va_end(args);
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

int check_single_mode( int count, ...) {
    va_list args;
    va_start(args, count);
    int expected_type = -1;

    for (int i = 0; i < count; i++) {
        char *reg = va_arg(args, char*);
        int current_type = (reg[0] == 'x') ? 1 : ((reg[0] == 'w') ? 0 : -1);
        if (equals(reg,"wzr")|| equals(reg,"xzr")) {
            continue;
        }
        terminate_execution(current_type == -1, "Invalid register prefix for reg %s", reg);

        if (expected_type == -1) {
            expected_type = current_type;  // set to first type encountered
        } else {
            terminate_execution(current_type != expected_type,
                                "Cannot have more than a single mode for this instruction");
        }

        // ensure no more letters encountered after type unless xzr or wzr
        char *ptr = reg + 1; // skip the type of register
        terminate_execution(*ptr == '\0',"Register missing index in %s",reg); // Ensure it's not just a singular letter
        while (*ptr != '\0') {
            // terminate if it is not a digit
            terminate_execution(!isdigit((unsigned char)*ptr), "Incorrectly formatted register: %s",reg );
            ptr++;
        }
    }
    va_end(args);
    terminate_execution(expected_type == -1, "No registers provided");
    return expected_type;
}

int32_t get_valid_register(char* reg) {
    // assume that the types are correct
    if (equals(reg,"wzr")|| equals(reg,"xzr")) {  //strcmp returns 0 if strings are equal
        return 31;                                      // ZR encoding
    }
    int32_t val = (int32_t)strtol(reg+1, NULL, 10); // ignore the first character of the reg
    terminate_execution(val>30 || val<0,
        "Register value should be between 30 and 0. For %s, we get value %d\n", reg,val);
    return val;
}
