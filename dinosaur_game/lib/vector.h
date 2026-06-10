#pragma once

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#define DEFAULT_CAPACITY 10

#define vector(T) struct { \
    T* data; \
    size_t type_size; \
    size_t capacity; \
    size_t length; \
}

// Initialise a vector to an initial capacity. Takes max of init_capacity and 1.
#define init_vector(vec, init_capacity, error, T) do { \
    vec.data = malloc((init_capacity > 0 ? init_capacity : 1) * sizeof(T)); \
    if (vec.data == NULL) { \
        printf("Could not allocate memory for vector elements!"); \
        error = 1; \
    } \
    vec.type_size = sizeof(T); \
    vec.capacity = init_capacity; \
    vec.length = 0; \
} while (0)

// Free the memory associated with the vector.
#define deinit_vector(vec) do { \
    if (vec.data == NULL) break; \
    free(vec.data); \
    vec.data = NULL; \
    vec.type_size = 0; \
    vec.capacity = 0; \
    vec.length = 0; \
} while (0)

// Add a value to the vector, resizing if necessary.
#define push(vec, val, error) do { \
    if (vec.data == NULL) break; \
    \
    if (vec.length >= vec.capacity) { \
        vec.capacity *= 2; \
        void* new_data = realloc(vec.data, vec.capacity * sizeof(vec.type_size)); \
        \
        if (new_data == NULL) { \
            printf("Could not allocate memory for adding another vector element!"); \
            error = 1; \
        } \
        \
        vec.data = new_data; \
    } \
    \
    vec.data[vec.length++] = val; \
} while (0)

// Remove element at index, maintaining its capacity.
// Make sure to free original element separately.
// This does nothing if the index is out of bounds.
#define remove_at(vec, idx) do { \
    if (vec.data == NULL || idx < 0 || idx >= vec.length) break; \
    \
    for (int j = idx; j < obstacles.length - 1; j++) { \
        vec.data[j] = obstacles.data[j + 1]; \
    } \
    \
    vec.length--; \
} while (0)

// Clear a vector, maintaining its capacity.
#define clear(vec) do { \
    if (vec.data == NULL) break; \
    vec.length = 0; \
} while (0)
