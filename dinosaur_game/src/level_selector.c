#include "../lib/drawers.h"
#include "../lib/app_types.h"
#include "../lib/vector.h"
#include "../lib/level_parser.h"
#include "../lib/buttons.h"
#include "../lib/game.h"

#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <assert.h>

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

        // Check which levels have been added to vector
        for (int i = 0; i < name_vec.length; i++) {
            printf("DEBUG: Name: %s, Filename: %s\n",
                name_vec.data[i].display_name, name_vec.data[i].filename ? name_vec.data[i].filename : "NULL");
        }

        check_files = 0; // To not check files again while on same screen
    }

    ClearBackground(COLOUR_BG); // Ensure the menu actually clears the screen canvas

    // Display title
    const char* title = "SELECT A LEVEL";
    int textWidth = MeasureText(title, TITLE_SIZE);
    Vector2 titlePos = { (GetScreenWidth() - textWidth) / 2.0f, 80.0f };
    DrawText( title, titlePos.x, GetScreenHeight()/4.0, TITLE_SIZE, COLOUR_TEXT);

    // Initialise a button for each vector entry
    size_t num_buttons = name_vec.length;
    struct button buttons[num_buttons];
    for (int i = 0; i < num_buttons; i++) {
        buttons[i] = INIT_BUTTON(name_vec.data[i].display_name);
    }

    // Calculate positions for level selection buttons to display on screen
    Vector2 positions[NUM_POS];
    for (int i = 0; i < NUM_POS; i++) {
        positions[i] = (Vector2){GetScreenWidth() * 0.2 * (i + 1),GetScreenHeight() / 2.0};
    }

    static int left_i = 0; // Index of left-most level to display

    // Draw < and > buttons if necessary
    if (num_buttons > NUM_POS) {
        Vector2 prev_vec = { GetScreenWidth() * 0.2, GetScreenHeight() * 0.75 };
        Vector2 next_vec = { GetScreenWidth() * 0.8, GetScreenHeight() * 0.75 };

        draw_button(&prev, prev_vec);
        draw_button(&next, next_vec);

        // Change left_i using < and > buttons with wrap around
        if (button_pressed(&prev, prev_vec)) {
            left_i -= NUM_POS;
            if (left_i < 0) {
                left_i = num_buttons / NUM_POS * NUM_POS;
            }
        }
        if (button_pressed(&next, next_vec)) {
            left_i += NUM_POS;
            if (left_i > num_buttons) {
                left_i = 0;
            }
        }
    }

    // Draw level selection buttons and let user make selection
    int selection = -1;
    for (int i = 0; i < NUM_POS; i++) {
        int index = left_i + i;
        assert(index >= 0);
        
        if (index < num_buttons) {
            draw_button(&buttons[index], positions[i]);
            if (button_pressed(&buttons[index], positions[i])) {
                selection = index;
            }
        }
    }

    // Only move on if nothing pressed this frame
    if (selection != -1) {
        assert(selection >= 0 && selection <= num_buttons);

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

        *level_ptr = fp;
        setup_game(&screen->game, fp);
        *level_ptr = fp;

        // Free name values returned by check_valid_format
        for (int i = 0; i < name_vec.length; i++) {
            free(name_vec.data[i].display_name);
        }
        deinit_vector(name_vec);
        left_i = 0;
        check_files = 1; // To re-check files on next screen entry
        screen->view = GAME_SCREEN;
    }
}
