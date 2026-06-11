/*
 * A data structure mapping labels to memory address in
 * the form of a hash table with functions for adding pairs
 * and looking up a label. Represented as an array of buckets.
 */

#pragma once

#include "vector.h"
#include <stdint.h>

#define NUM_BUCKETS 25

struct entry {
    char* label;
    uint32_t hash;
    uint32_t address;
};

typedef vector(struct entry) bucket;
// A symbol table is a hash table containg label-address pairs.
typedef bucket symbol_table[NUM_BUCKETS];

// Initialise all the buckets in the table.
int init_symbol_table(symbol_table* table);
// Free all the buckets in the table.
void deinit_symbol_table(symbol_table* table);
// Uses the djb2 hash function to hash the label.
uint32_t hash_label(char* label);
// Returns the address of a given label, or -1 on failure.
uint32_t lookup(symbol_table* table, char* label);
// Adds a new label-address pair to the table.
int add_entry(symbol_table* table, char* label, uint32_t address);
