#include "../lib/game.h"
#include "../lib/drawers.h"
#include "../lib/app_types.h"
#include "../lib/vector.h"
#include "../lib/level_parser.h"

#include <string.h>
#include <dirent.h>
#include <limits.h>

void draw_level_selector(struct screen* screen, FILE** level_ptr) {
    static int check_files = 1;
    static vector(struct level_display) name_vec;

    // Don't update and validate files every frame, only on first entry to this screen
    if (check_files) {
        printf("DEBUG: this message should only appear once\n");

        init_vector(name_vec, 8, struct level_display);
        DIR* levels_dir;
        struct dirent* entry;

        levels_dir = opendir(LEVELS_DIR);
        if (levels_dir == NULL) {
            fprintf(stderr, "Unable to read directory");
        }

        // Add valid display names and filenames to vector
        struct level_display infinite_pair = {strdup("Infinite Runner"), NULL};
        push(name_vec, infinite_pair);
        while ((entry = readdir(levels_dir))) {
            // Skip if not a file (e.g. a directory)
            if (entry->d_type != DT_REG) {
                fprintf(stderr, "INVALID FILE in %s: %s not a DT_REG type file\n", LEVELS_DIR, entry->d_name);
                continue;
            }

            // Skip if not a .txt file
            char* extension = strrchr(entry->d_name, '.');
            if (!extension || extension == entry->d_name || strcmp(extension, ".txt") != 0) {
                fprintf(stderr, "INVALID FILE in %s: %s not a .txt file\n", LEVELS_DIR, entry->d_name);
                continue;
            }

            // If file format is valid, add to vector
            char* name = check_valid_format(entry->d_name);
            if (name) {
                struct level_display next_pair = {name, entry->d_name};
                push(name_vec, next_pair);
            }
        }

        check_files = 0; // To not check files again while on same screen
    }



    for (int i = 0; i < name_vec.length; i++) {
        printf("DEBUG: Name: %s, Filename: %s\n",
            name_vec.data[i].display_name, name_vec.data[i].filename ? name_vec.data[i].filename : "NULL");
    }

    // TODO render buttons on screen, select index from button click.
    // Display < and > buttons if too many levels for one screen?

    int selection = 0; // TODO hardcoded for now, button selection should replace this.



    assert(selection >= 0 && selection < name_vec.length);
    FILE* fp = NULL;

    // If user selected a level (not infinite mode), open the file
    char* filename = name_vec.data[selection].filename;
    if (filename != NULL) {
        // Add path to front of filename then open
        char path_and_name[PATH_MAX];
        snprintf(path_and_name, PATH_MAX, "%s/%s", LEVELS_DIR, filename);
        fp = fopen(path_and_name, "r");
        assert(fp != NULL);

        // Seek to obstacles header
        char line_buf[MAX_LINE_LENGTH];
        char* line = "";
        while (strcmp(line, OBSTACLES_HEADER) != 0) {
            line = read_line(fp, line_buf, MAX_LINE_LENGTH);
        }
    }

    setup_game(&screen->game, fp);
    *level_ptr = fp; // Set pointer argument for caller (main) to use

    // Free name values returned by check_valid_format
    for (int i = 1; i < name_vec.length; i++) {
        free(name_vec.data[i].display_name);
    }
    deinit_vector(name_vec);
    check_files = 1; // To re-check files on next screen entry
    screen->view = GAME_SCREEN;
}
