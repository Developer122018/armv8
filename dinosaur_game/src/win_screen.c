#include "../lib/drawers.h"
#include "../lib/buttons.h"
#include "../lib/app_types.h"

#include "raylib.h"

void draw_win_screen(struct screen* screen) {
    ClearBackground(COLOUR_BG_WIN);
    DrawText("VICTORYYY!", VIRTUAL_W / 2.0 - MeasureText("VICTORYYY!",40) / 2.0, VIRTUAL_H / 3.0, 40, COLOUR_TEXT);

    char score_text[50];
    sprintf(score_text, "Final Score: %.2f seconds", screen->score_board.last_score);
    DrawText(score_text, VIRTUAL_W / 2.0 - MeasureText(score_text,20) / 2.0, VIRTUAL_H / 2.0, 20, COLOUR_TEXT);

    // DrawText("Press ENTER to return to Level Select", VIRTUAL_W /2.0- 180,
    //     VIRTUAL_H * 0.7, 16, COLOUR_TEXT);
    Vector2 to_menu_pos = { VIRTUAL_W / 2.0f , VIRTUAL_H * 2.0f / 3.0f };
    to_menu.bg_colour = COLOUR_BG_WIN;
    to_menu.accent = COLOUR_WIN_ACCENT;
    draw_button(&to_menu, to_menu_pos);
    if (button_pressed(&to_menu,to_menu_pos)) {
        screen->view = LEVEL_SELECT;
    }
}
