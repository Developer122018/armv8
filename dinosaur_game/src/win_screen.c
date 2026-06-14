#include "../lib/drawers.h"
#include "../lib/buttons.h"

#include "raylib.h"

void draw_win_screen(struct screen* screen) {
    ClearBackground(GREEN);
    DrawText("VICTORYYY!", GetScreenWidth()/ 2.0 -100, GetScreenHeight() /3.0, 40, WHITE);

    char score_text[50];
    sprintf(score_text, "Final Score: %.2f seconds", screen->score_board.last_score);
    DrawText(score_text, GetScreenWidth() /2.0- 120, GetScreenHeight() /2.0, 20, WHITE);

    DrawText("Press ENTER to return to Level Select", GetScreenWidth() /2.0- 180,
        GetScreenHeight() * 0.7, 16, LIGHTGRAY);

    if (IsKeyPressed(KEY_ENTER)) {
        screen->view = MENU;
    }
}
