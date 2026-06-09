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
        init_vector((*table)[i], DEFAULT_CAPACITY, error, bucket);
    }
    return error;
}

void deinit_symbol_table(symbol_table* table) {
    for (size_t i = 0; i < NUM_BUCKETS; i++) {
        deinit_vector((*table)[i]);
    }
}

uint32_t hash_label(char* label) {
    uint32_t hash = 5381;

    while (*label != '\0') {
        // So we don't accidentally get sign extensions, we cast.
        hash += (hash << 5) + (unsigned char) (*(label++));
    }

    return hash;
}

uint32_t lookup(symbol_table* table, char* label) {
    // Note that 1 and 2 can't be a valid address (they are all
    // multiples of 4) so these are fine to use as return values.

    uint32_t hash = hash_label(label);
    bucket* b = *table + hash % NUM_BUCKETS;

    if (b->data == NULL) {
        printf("Use after free of table bucket!");
        return 1;
    }

    for (size_t i = 0; i < b->length; i++) {
        // We have a hash comparison to prevent expensive string comparisons on most entries.
        if (hash == b->data[i].hash && strcmp(b->data[i].label, label) == 0) {
            return b->data[i].address;
        }
    }

    return 2;
}

int add_entry(symbol_table* table, char* label, uint32_t address) {
    int error = 0;

    // 1 for error, 2 for non-existent, otherwise already exists.
    switch (lookup(table, label)) {
        case 1:
            error = 1;
            break;
        case 2: {
            uint32_t hash = hash_label(label);
            bucket* b = *table + hash % NUM_BUCKETS;

            struct entry e = {
                label,
                hash,
                address,
            };

            push((*b), e, error);
            break;
        }
        default:
            error = 1;
            break;
    }

    return error;
}
