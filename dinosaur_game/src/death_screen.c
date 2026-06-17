#include "../lib/drawers.h"
#include "../lib/buttons.h"
#include "../lib/app_types.h"

#include "raylib.h"

void draw_death_screen(struct screen* screen) {
    ClearBackground(COLOUR_BG_LOSE);

    DrawText("YOU DIED!!", VIRTUAL_W/2.0 - MeasureText("YOU DIED!!", TITLE_SIZE)/2.0,
     VIRTUAL_H/3.0, TITLE_SIZE, COLOUR_TEXT);

    char score_text[50];
    sprintf(score_text, "Final Score: %.2f seconds", screen->score_board.last_score);
    DrawText(score_text, VIRTUAL_W / 2.0 - MeasureText(score_text, 20)/2.0,
    VIRTUAL_H * 4.0f / 7.0f, 20, COLOUR_TEXT);

    Vector2 to_menu_pos = { VIRTUAL_W / 2.0 , VIRTUAL_H * 2.0f / 3.0f };
    to_menu.bg_colour = COLOUR_BG_LOSE;
    to_menu.accent = COLOUR_LOSE_ACCENT;

    draw_button(&to_menu, to_menu_pos);
    if (button_pressed(&to_menu,to_menu_pos))
    {
        screen->view = LEVEL_SELECT;
    }
}
