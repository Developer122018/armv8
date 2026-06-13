#pragma once

#include "app_types.h"

#define MAX_LINE_LENGTH 256
#define NAME_HEADER "name:"
#define OBSTACLES_HEADER "obstacles:"

#define NULLSTR(s) ((s) ? (s) : "NULL")

// Writes the contents of the next non-empty line to the buffer, excluding single-line comments.
// Returns NULL if end of file reached, otherwise returns the pointer to the buffer.
char* read_line(FILE* level, char* buf, int buf_size);

// Reads the next line, which contains space-separated values. Updates the game state with these values.
// PRE: the file is formatted correctly
// PRE: the stream points to a line in the "obstacles" section
void parse_obstacle(struct game* game, FILE* level);

// Checks that the file is formatted correctly. Returns the level name if correct, NULL otherwise.
// Make sure filename is not NULL and points to an existing file
char* check_valid_format(char* filename);