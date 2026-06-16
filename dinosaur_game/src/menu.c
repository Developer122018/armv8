#include "../lib/drawers.h"
#include "../lib/buttons.h"
#include "../lib/game.h"

#include "raylib.h"

void draw_menu(struct screen* screen) {
    ClearBackground(COLOUR_BG);
    DrawText("DINOSAUR GAME (RAWRR)", GetScreenWidth() / 2.0 - MeasureText("DINOSAUR GAME (RAWRR)", TITLE_SIZE)/2.0, GetScreenHeight() / 3.0, TITLE_SIZE, COLOUR_TEXT);

    Vector2 to_game_pos = { GetScreenWidth() / 2.0, 2.0*GetScreenHeight() / 3.0 };
    draw_button(&to_game, to_game_pos);

    if (button_pressed(&to_game, to_game_pos)) {
        screen->view = LEVEL_SELECT;
    }
}
