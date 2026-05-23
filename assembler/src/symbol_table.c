#include "../lib/symbol_table.h"
#include "../lib/vector.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int init_symbol_table(symbol_table* table) {
    int error = 0;
    for (size_t i = 0; i < NUM_BUCKETS; i++) {
        init_vector((*table[i]), DEFAULT_CAPACITY, error);
    }
    return error;
}

void deinit_symbol_table(symbol_table* table) {
    for (size_t i = 0; i < NUM_BUCKETS; i++) {
        deinit_vector((*table[i]));
    }
}

uint32_t hash_label(char* label) {
    uint32_t hash = 5381;

    while (*label != '\0') {
        // So we don't accidentally get sign extensions, we cast.
        hash = ((hash << 5) + hash) + (unsigned char) (*(label++));
    }

    return hash;
}

int lookup(symbol_table* table, char* label) {
    bucket* b = table[hash_label(label) % NUM_BUCKETS];

    if (b->data == NULL) {
        printf("Use after free of table bucket!");
        return 1;
    }

    for (size_t i = 0; i < b->length; b++) {
        if (strcmp(b->data[i].label, label) == 0) {
            return b->data[i].address;
        }
    }

    return 2;
}

int add_entry(symbol_table* table, char* label, uint32_t address) {
    switch (lookup(table, label)) {
        case 1:
        case 2:
            printf("Duplicate symbol table label entry!");
            return 1;
    }

    int error = 0;
    bucket* b = table[hash_label(label) % NUM_BUCKETS];
    struct entry e = {
        label,
        address,
    };
    push((*b), e, error);
    return error;
}
