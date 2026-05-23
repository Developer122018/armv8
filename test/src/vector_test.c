#include "../../assembler/lib/vector.h"
#include <assert.h>

void vector_init_deinit_test() {
    printf("\nStarting vector init/deinit test...\n");

    vector(int) ints;
    vector(char*) strings;
    vector(double) doubles;

    int error = 0;
    printf("Initialising int vector...\n");
    init_vector(ints, 4, error, int);
    assert(!error);
    assert(ints.data != NULL);
    assert(ints.capacity == 4);
    assert(ints.length == 0);
    assert(ints.type_size == sizeof(int));

    printf("Initialising string vector...\n");
    init_vector(strings, 7, error, char*);
    assert(!error);
    assert(strings.data != NULL);
    assert(strings.capacity == 7);
    assert(strings.length == 0);
    assert(strings.type_size == sizeof(char*));

    printf("Initialising double vector...\n");
    init_vector(doubles, 23, error, double);
    assert(!error);
    assert(doubles.data != NULL);
    assert(doubles.capacity == 23);
    assert(doubles.length == 0);
    assert(doubles.type_size == sizeof(double));

    printf("Deinitialising int vector...\n");
    deinit_vector(ints);
    assert(ints.data == NULL);
    assert(ints.capacity == 0);
    assert(ints.length == 0);
    assert(ints.type_size == 0);

    printf("Deinitialising string vector...\n");
    deinit_vector(strings);
    assert(strings.data == NULL);
    assert(strings.capacity == 0);
    assert(strings.length == 0);
    assert(strings.type_size == 0);

    printf("Deinitialising double vector...\n");
    deinit_vector(doubles);
    assert(doubles.data == NULL);
    assert(doubles.capacity == 0);
    assert(doubles.length == 0);
    assert(doubles.type_size == 0);

    printf("Passed vector init/deinit test...\n");
}

void vector_push_test() {
    printf("\nStarting vector push test...\n");

    vector(float) floats;
    int error = 0;
    init_vector(floats, 4, error, float);
    assert(!error);

    printf("Pushing floats to vector...\n");

    for (int i = 0; i < 121; i++) {
        push(floats, i / 2.0, error);
        assert(!error);
    }

    assert(floats.capacity == 128);
    assert(floats.length == 121);
    assert(floats.type_size == sizeof(float));
    assert(floats.data != NULL);
    for (int i = 0; i < 121; i++) {
        assert(floats.data[i] == i / 2.0);
    }

    deinit_vector(floats);

    printf("Passed vector push test...\n");
}
