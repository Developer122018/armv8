#include "../lib/drawers.h"
#include "../lib/buttons.h"
#include "../lib/game.h"

#include "raylib.h"

void draw_menu(struct screen* screen) {
    ClearBackground(LIGHTGRAY);
    DrawText("TODO (go to level selector instead of infinite game, buttons, draw scoreboard)", GetScreenWidth() / 2, GetScreenHeight() / 2, 12, BLACK);

    Vector2 to_game_pos = { GetScreenWidth() / 2.0, GetScreenHeight() / 3.0 };
    draw_button(&to_game, to_game_pos);

    // TODO this should go in level selector once that's done
    if (
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
        && CheckCollisionPointRec(GetMousePosition(), (Rectangle) {
            to_game_pos.x,
            to_game_pos.y,
            to_game.box.width,
            to_game.box.height,
        })
    ) {
        // TODO Should have some sort of mode (eg, infinite, a specific
        // level, etc.) selection logic, perhaps in setup_game
        setup_game(&screen->game);
        screen->view = GAME_SCREEN;
    }
}
