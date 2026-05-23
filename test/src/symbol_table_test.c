#include "../../assembler/lib/symbol_table.h"
#include <assert.h>
#include <stdio.h>

void symbol_table_init_deinit_test() {
    printf("\nStarting symbol table init/deinit test...\n");

    symbol_table table;
    printf("Intialising symbol table...\n");

    assert(init_symbol_table(&table) != 1);
    for (int i = 0; i < NUM_BUCKETS; i++) {
        assert(table[i].data != NULL);
        assert(table[i].type_size == sizeof(bucket));
        assert(table[i].capacity == DEFAULT_CAPACITY);
        assert(table[i].length == 0);
    }

    add_entry(&table, "hello", 12);
    printf("Deintialising symbol table...\n");

    deinit_symbol_table(&table);
    for (int i = 0; i < NUM_BUCKETS; i++) {
        assert(table[i].data == NULL);
        assert(table[i].type_size == 0);
        assert(table[i].capacity == 0);
        assert(table[i].length == 0);
    }

    printf("Passed symbol table init/deinit test...\n");
}

void symbol_table_hash_label_test() {
    printf("\nStarting symbol table hash label test...\n");
    assert(hash_label("first_label") == 2122533516);
    assert(hash_label("a") == 177670);
    assert(hash_label("") == 5381);
    assert(hash_label(" ") == 177605);
    assert(hash_label("asdasd1e12edsac") == 3638199886);
    assert(hash_label("sKi13nN#4>?") == 1591013088);
    printf("Passed symbol table hash label test...\n");
}

void symbol_table_add_lookup_test() {
    printf("\nStarting symbol table add/lookup test...\n");

    symbol_table table;
    init_symbol_table(&table);

    assert(lookup(&table, "hello world") == 2);
    assert(add_entry(&table, "hello world", 48) == 0);
    assert(lookup(&table, "hello world") == 48);
    assert(add_entry(&table, "hello world", 12) == 1);

    assert(lookup(&table, "bobby") == 2);
    assert(add_entry(&table, "bobby", 12) == 0);
    assert(lookup(&table, "bobby") == 12);
    assert(add_entry(&table, "bobby", 4) == 1);

    assert(lookup(&table, "123123") == 2);
    assert(add_entry(&table, "123123", 53) == 0);
    assert(lookup(&table, "123123") == 53);
    assert(add_entry(&table, "123123", 2) == 1);

    deinit_symbol_table(&table);

    printf("Passed symbol table add/lookup test...\n");
}
