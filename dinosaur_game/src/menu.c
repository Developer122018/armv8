#include "../lib/drawers.h"
#include "../lib/buttons.h"
#include "../lib/app_types.h"

#include "raylib.h"

void draw_menu(struct screen* screen) {
    ClearBackground(COLOUR_BG);
    DrawText("DINOSAUR GAME (RAWRR)",
        VIRTUAL_W / 2.0 - MeasureText("DINOSAUR GAME (RAWRR)", TITLE_SIZE) / 2.0,
        VIRTUAL_H / 3.0, TITLE_SIZE, COLOUR_TEXT);

    Vector2 to_game_pos = { VIRTUAL_W / 2.0f, VIRTUAL_H * 2.0f / 3.0f };
    draw_button(&to_game, to_game_pos);

    if (button_pressed(&to_game, to_game_pos)) {
        screen->view = LEVEL_SELECT;
    }
}
