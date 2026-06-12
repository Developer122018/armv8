#pragma once

#include "app_types.h"

#define MAX_LINE_LENGTH 256

// Returns the contents of the next non-empty line, excluding comments. Returns NULL if end of file reached.
char* read_line(FILE* level);

// Reads the next line, which contains space-separated values. Updates the game state with these values.
// PRE: the file is formatted correctly
// PRE: the stream points to a line in the "obstacles" section
void parse_obstacle(struct game* game, FILE* level);

// Checks that the file is formatted correctly. Returns the level name if correct, NULL otherwise.
char* check_valid_format(FILE* level); // TODO write and call in level selection