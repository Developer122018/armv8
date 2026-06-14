#include "../lib/drawers.h"
#include "../lib/buttons.h"

#include "raylib.h"

void draw_death_screen(struct screen* screen) {
    ClearBackground(LIGHTGRAY);
    DrawText("TODO (scoreboard, buttons)", GetScreenWidth() / 2, GetScreenHeight() / 2, 12, BLACK);

    char score_text[50];
    sprintf(score_text, "Final Score: %.2f seconds", screen->score_board.last_score);
    DrawText(score_text, GetScreenWidth() /2.0- 120, 4.0*GetScreenHeight() /7.0, 20, BLACK);

    Vector2 to_menu_pos = { GetScreenWidth() / 2.0, GetScreenHeight() / 3.0 };
    draw_button(&to_menu, to_menu_pos);
    if (button_pressed(&to_menu,to_menu_pos))
    {
        screen->view = MENU;
    }
}
