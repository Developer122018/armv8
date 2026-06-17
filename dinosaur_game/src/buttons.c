#include "../lib/buttons.h"
#include "../lib/drawers.h"
#include "../lib/game.h"
#include "../lib/app_types.h"

#include "raylib.h"

struct button to_menu = INIT_BUTTON("Go to Menu");
struct button to_game = INIT_BUTTON("Start Game");
struct button prev = INIT_BUTTON("<");
struct button next = INIT_BUTTON(">");

static Vector2 GetVirtualMousePos() {
    Vector2 vec = GetMousePosition();
    vec.x = (vec.x - vs.x_offset) / vs.scale;
    vec.y = (vec.y - vs.y_offset) / vs.scale;
    return vec;
}

void draw_button(struct button* button, Vector2 position) {
    //set new button height and width depending on new screen size
    button->box.height = BUTTON_HEIGHT;
    button->box.width = BUTTON_WIDTH;
    Rectangle buttonRect = (Rectangle){BUTTON_X, BUTTON_Y, button->box.width, button->box.height};

    bool isHovered = CheckCollisionPointRec(GetVirtualMousePos(), buttonRect);
    if (isHovered) {
        DrawRectangleRec(buttonRect, button->accent);
        DrawRectangleLinesEx(buttonRect, 2, WHITE); // add border

    } else {
        DrawRectangleRec(buttonRect, button->bg_colour);
    }
    DrawText(button->label, position.x - MeasureText(button->label, FONT_SIZE) / 2.0,
         position.y - FONT_SIZE / 2.0, FONT_SIZE, button->fg_colour);
}

int button_pressed(struct button* button, Vector2 position) {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
        && CheckCollisionPointRec(GetVirtualMousePos(), (Rectangle) {
            BUTTON_X,
            BUTTON_Y,
            button->box.width,
            button->box.height,
        });
}
