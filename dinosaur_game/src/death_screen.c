#include "../lib/drawers.h"
#include "../lib/buttons.h"

#include "raylib.h"

void draw_death_screen(struct screen* screen) {
    ClearBackground(LIGHTGRAY);
    DrawText("TODO (scoreboard, buttons)", GetScreenWidth() / 2, GetScreenHeight() / 2, 12, BLACK);

    Vector2 to_menu_pos = { GetScreenWidth() / 2.0, GetScreenHeight() / 3.0 };
    draw_button(&to_menu, to_menu_pos);

    if (
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
        && CheckCollisionPointRec(GetMousePosition(), (Rectangle) {
            to_menu_pos.x,
            to_menu_pos.y,
            to_menu.box.width,
            to_menu.box.height,
        })
    ) {
        screen->view = MENU;
    }
}
