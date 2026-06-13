#include "../lib/game.h"
#include "../lib/drawers.h"
#include "../lib/level_parser.h"

#include <string.h>

void draw_level_selector(struct screen* screen, FILE** level) {
    FILE* fp = NULL;

    // // TODO temporary section hardcoded for testing
    // FILE* fp = fopen("assets/levels/example_level.txt", "r");
    //
    // char line_buf[MAX_LINE_LENGTH];
    // char* line = "";
    // while (strcmp(line, "obstacles:") != 0) {
    //     line = read_line(fp, line_buf, MAX_LINE_LENGTH);
    // }

    setup_game(&screen->game, fp);
    *level = fp;
    screen->view = GAME_SCREEN;
}

// Loop through files in levels directory, count and initialise array of that size
// Loop through files again, parse names and add to array
// Display button for each array entry, < and > buttons if too many for one screen
// Once level selected, fopen it, parse to obstacles section in the file, then return FILE* pointer