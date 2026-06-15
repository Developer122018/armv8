#include "../lib/level_parser.h"
#include "../lib/game.h"
#include "../lib/app_types.h"

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <limits.h>

char* read_line(FILE* level, char* buf, int buf_size) {
    *buf = '\0'; // To initially trigger while loop

    // Skip all empty lines, then return the first non-empty one
    while (*buf == '\0') {
        // Check if reached end of file
        if (fgets(buf, buf_size, level) == NULL) {
            return NULL;
        }

        // Cut off the line after first "//" if present, the remainder is a comment
        char* comment = strstr(buf, "//");
        if (comment != NULL) {
            *comment = '\0';
        }

        // Remove '\n' in line if present
        char* newline = strrchr(buf, '\n');
        if (newline != NULL) {
            *newline = '\0';
        }

        char* ret = strrchr(buf, '\r');
        if (ret != NULL) {
            *ret = '\0';
        }
    }
    return buf;
}

void parse_obstacle(struct game* game, FILE* level) {
    char obstacle[MAX_LINE_LENGTH];

    // Update values if read_line didn't reach end of file
    if (read_line(level, obstacle, MAX_LINE_LENGTH) != NULL) {
        // Parse values
        char* time = strtok(obstacle, " ");
        char* y = strtok(NULL, " ");
        char* width = strtok(NULL, " ");
        char* height = strtok(NULL, " ");
        char* speed = strtok(NULL, " ");

        game->next_spawn += strtol(time, NULL, 10);
        // TODO time is after previous obstacle, if you want to make it time from start then game should store start_time
        game->next_obstacle->pos_x = OBSTACLE_INITIAL_X;
        game->next_obstacle->pos_y = strtof(y, NULL) + FLOOR;
        game->next_obstacle->width = strtof(width, NULL);
        game->next_obstacle->height = strtof(height, NULL);
        game->next_obstacle->speed = strtof(speed, NULL);
    } else {
        // Set next_spawn to 0 to indicate all obstacles have been parsed.
        // It can never normally be 0 as it increments from time of game start.
        game->next_spawn = 0;
    }
}

static int check_float(char* filename, char* to_check, char* name) {
    char* endptr;
    strtof(to_check, &endptr);
    if (to_check == endptr) {
        fprintf(stderr, "Error in %s: %s cannot be parsed as float, found %s = \"%s\"\n",
            filename, name, name, to_check);
        return 0;
    }
    return 1;
}

char* check_valid_format(char* filename) {
    // Add path to front of filename then open
    char path_and_name[PATH_MAX];
    snprintf(path_and_name, PATH_MAX, "%s/%s", LEVELS_DIR, filename);
    FILE* level = fopen(path_and_name, "r");
    assert(level != NULL);

    char name_buf[MAX_LINE_LENGTH];
    char line_buf[MAX_LINE_LENGTH];

    // Check file starts with name header
    char* line = read_line(level, line_buf, MAX_LINE_LENGTH);
    if (!line || strcmp(line, NAME_HEADER) != 0) {
        fprintf(stderr, "FORMAT ERROR in %s: expected %s header, found %s\n", filename, NAME_HEADER, NULLSTR(line));
        goto fail;
    }

    // Check name exists (EOF or obstacles header not reached)
    char* name = read_line(level, name_buf, MAX_LINE_LENGTH);
    if (!name || strcmp(name, OBSTACLES_HEADER) == 0) {
        fprintf(stderr, "FORMAT ERROR in %s: missing level name\n", filename);
        goto fail;
    }

    // Check next line after name is obstacles header
    line = read_line(level, line_buf, MAX_LINE_LENGTH);
    if (!line || strcmp(line, OBSTACLES_HEADER) != 0) {
        fprintf(stderr, "FORMAT ERROR in %s: expected %s header, found %s\n",
            filename, OBSTACLES_HEADER, NULLSTR(line));
        goto fail;
    }

    // Check that all obstacle lines have correct arguments
    while ((line = read_line(level, line_buf, MAX_LINE_LENGTH)) != NULL) {
        // Parse values
        char* time = strtok(line, " ");
        char* y = strtok(NULL, " ");
        char* width = strtok(NULL, " ");
        char* height = strtok(NULL, " ");
        char* speed = strtok(NULL, " ");

        // Check for any strtok failure
        if (!time || !y || !width || !height || !speed) {
            fprintf(stderr, "FORMAT ERROR in %s: incomplete obstacle definition, found %s %s %s %s %s\n",
                filename, NULLSTR(time), NULLSTR(y), NULLSTR(width), NULLSTR(height), NULLSTR(speed));
            goto fail;
        }

        // Check that all values are correct numeric format
        char* endptr;
        strtol(time, &endptr, 10);
        if (time == endptr) {
            fprintf(stderr, "FORMAT ERROR in %s: time cannot be parsed as long integer, found time = \"%s\"\n", filename, time);
            goto fail;
        }

        if (!check_float(filename, y, "y")) goto fail;
        if (!check_float(filename, width, "width")) goto fail;
        if (!check_float(filename, height, "height")) goto fail;
        if (!check_float(filename, speed, "speed")) goto fail;
    }

    // Success - all lines are formatted correctly

    fclose(level);
    char* to_return = strdup(name);
    assert(to_return != NULL);
    return to_return; // free in usages

    fail:
        fclose(level);
        return NULL;
}
