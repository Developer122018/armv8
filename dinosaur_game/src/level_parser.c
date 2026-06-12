#include "../lib/level_parser.h"
#include "../lib/game.h"

#include <stdio.h>
#include <string.h>
#include <assert.h>

char* read_line(FILE* level) {
    char* line = malloc(MAX_LINE_LENGTH);
    assert(line != NULL);
    *line = '\0'; // To initially trigger while loop

    // Skip all empty lines, then return the first non-empty one
    while (strcmp(line, "") == 0) {
        // Reached end of file
        if (fgets(line, MAX_LINE_LENGTH, level) == NULL) {
            return NULL;
        }

        // Cut off the line after first "//" if present, the remainder is a comment
        char* comment = strstr(line, "//");
        if (comment != NULL) {
            *comment = '\0';
        }

        // Remove '\n' in line if present
        char* newline = strrchr(line, '\n');
        if (newline != NULL) {
            *newline = '\0';
        }
    }
    return line; // free in usages
}

void parse_obstacle(struct game* game, FILE* level) {
    char* obstacle = read_line(level);

    // Update values if read_line didn't reach end of file or the "name" section
    if (obstacle != NULL && strcmp(obstacle, "name:") != 0) {
        // Parse values
        char* time = strtok(obstacle, " ");
        char* y = strtok(NULL, " ");
        char* width = strtok(NULL, " ");
        char* height = strtok(NULL, " ");
        char* speed = strtok(NULL, " ");

        game->next_spawn += strtol(time, NULL, 10);
        // TODO time is after previous obstacle, if you want to make it time from start then game should store start_time
        game->next_obstacle->pos_x = OBSTACLE_INITIAL_X;
        game->next_obstacle->pos_x = strtof(y, NULL) + FLOOR;
        game->next_obstacle->height = strtof(width, NULL);
        game->next_obstacle->height = strtof(height, NULL);
        game->next_obstacle->height = strtof(speed, NULL);
    } else {
        // Set next_spawn to 0 to indicate all obstacles have been parsed.
        // It can never normally be 0 as it increments from time of game start.
        game->next_spawn = 0;
    }
    free(obstacle);
}
