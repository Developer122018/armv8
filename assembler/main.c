#include "./lib/parser.h"
#include "./lib/symbol_table.h"
#include "./lib/vector.h"
#include <assert.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// It is safe to assume that each line of assembly is within 128 characters.
#define BUFFER_SIZE 128

int main(int argc, char** argv) {
    assert(argc == 3 && "Incorrect number of arguments: ./assemble <file_in> <file_out>");

    FILE* file_in = fopen(argv[1], "r");
    assert(file_in != NULL && "Input file does not exist!");
    FILE* file_out = fopen(argv[2], "wb");

    symbol_table table;
    vector(char*) instructions;
    vector(char*) table_strs;
    vector(int32_t) bin;

    int symbol_error = init_symbol_table(&table);
    int instr_error = 0, table_strs_error = 0, bin_error = 0;

    init_vector(instructions, DEFAULT_CAPACITY, instr_error, char*);
    init_vector(table_strs, DEFAULT_CAPACITY, table_strs_error, char*);
    init_vector(bin, DEFAULT_CAPACITY, bin_error, int32_t);

    vector(uint32_t) instr_addresses;
    int instr_addr_error = 0;
    init_vector(instr_addresses, DEFAULT_CAPACITY, instr_addr_error, uint32_t);

    if (symbol_error || instr_error || table_strs_error || bin_error || instr_addr_error) {
        goto deinit;
    }

    char buffer[BUFFER_SIZE];
    uint32_t address = 0;

    // Pre: assembly program is syntactically correct.
    while (fgets(buffer, BUFFER_SIZE, file_in)) {
        // Handle empty line and trim.
        size_t start = 0, end = strlen(buffer) - 1;

        for (size_t i = 0; i <= end; i++) {
            if (!isspace(buffer[i])) {
                start = i;
                break;
            }
        }

        if (start == end) {
            continue;
        }

        for (size_t i = end; i >= start; i--) {
            if (!isspace(buffer[i])) {
                end = i;
                // Safe indexing as at least '\0' exists after end.
                buffer[i + 1] = '\0';
                break;
            }
        }

        // Allocate line of assembly and put in relevant container.
        int is_label = 0;
        if (buffer[end] == ':') {
            buffer[end] = '\0';
            end--;
            is_label = 1;
        }

        char* str = malloc(end + 2 - start); // add an extra byte for the terminator '/0'
        if (str == NULL) {
            printf("Could not allocate space for assembly line!");
            goto deinit;
        }
        strcpy(str, buffer + start);

        int push_error = 0;
        if (is_label) {
            int error = add_entry(&table, str, address);
            if (error) {
                free(str);
                goto deinit;
            }
            push(table_strs, str, push_error);
        } else {
            push(instructions, str, push_error);

            int addr_push_error = 0;
            push(instr_addresses, address, addr_push_error);
            if (addr_push_error) push_error = 1;

            address += 4;
        }

        if (push_error) {
            free(str);
            goto deinit;
        }
    }

    for (size_t i = 0; i < instructions.length; i++) {
        int32_t out;
        if (instructions.data[i][0] == '.') {
            out = parse_int(instructions.data[i] + 5); // +5 since '.int ' takes 5 chars.
        } else {
            out = parse_instruction(instructions.data[i], &table, instr_addresses.data[i]);
        }

        // Bytes are forced into little endian format.
        unsigned char bytes[4] = {
            out & 0xFF,
            (out >> 8) & 0xFF,
            (out >> 16) & 0xFF,
            (out >> 24) & 0xFF
        };

        if (fwrite(bytes, 1, 4, file_out) < 4) {
            printf("Could not write data!");
            goto deinit;
        }
    }

    deinit:
        for (size_t i = 0; i < table_strs.length; i++) {
            free(table_strs.data[i]);
        }
        for (size_t i = 0; i < instructions.length; i++) {
            free(instructions.data[i]);
        }
        deinit_symbol_table(&table);
        deinit_vector(instructions);
        deinit_vector(table_strs);
        deinit_vector(bin);
        deinit_vector(instr_addresses);

        fclose(file_in);
        fclose(file_out);
}
