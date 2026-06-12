#include "../lib/game.h"
#include "../lib/drawers.h"

void draw_level_selector(struct screen* screen, FILE** level) {
    FILE* fp = NULL;
    // FILE* fp = fopen("assets/levels/example_level.txt", "r"); // TODO hardcoded for testing
    setup_game(&screen->game, fp);
    *level = fp;
    screen->view = GAME_SCREEN;
}

// Loop through files in levels directory, count and initialise array of that size
// Loop through files again, parse names and add to array
// Display button for each array entry, < and > buttons if too many for one screen
// Once level selected, fopen it, parse to obstacles section in the file, then return FILE* pointer