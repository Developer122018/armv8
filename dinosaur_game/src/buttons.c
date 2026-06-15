#include "../lib/buttons.h"

#include "raylib.h"
#include "../lib/drawers.h"
#include "../lib/game.h"


struct button to_menu = { "Go To Menu", (struct dimensions) { 0, 0 }, COLOUR_ACCENT, COLOUR_TEXT };
struct button to_game = { "Start Game", (struct dimensions) { 0, 0 }, COLOUR_ACCENT, COLOUR_TEXT  };
struct button to_infinite = { "Infinite", (struct dimensions) { 0, 0 }, COLOUR_ACCENT, COLOUR_TEXT  };
struct button to_lev1 = { "Level 1", (struct dimensions) { 0, 0 }, COLOUR_ACCENT, COLOUR_TEXT  };
struct button to_lev2 = { "Level 2", (struct dimensions) { 0, 0 }, COLOUR_ACCENT, COLOUR_TEXT  };
struct button to_lev3 = { "Level 3", (struct dimensions) { 0, 0 }, COLOUR_ACCENT, COLOUR_TEXT  };


void draw_button(struct button* button, Vector2 position) {

    //set new button height and width depending on new screen size
    button->box.height = BUTTON_HEIGHT;
    button->box.width = BUTTON_WIDTH;
    Rectangle buttonRect = (Rectangle){position.x, position.y, button->box.width, button->box.height};

    bool isHovered = CheckCollisionPointRec(GetMousePosition(),buttonRect);
    if (isHovered) {
        DrawRectangleRec(buttonRect, COLOUR_ACCENT);
        DrawRectangleLinesEx(buttonRect, 2, WHITE); // add border
    } else {
        DrawRectangleRec(buttonRect, COLOUR_BG);
    }
    DrawText(button->label, position.x+BUTTON_WIDTH/2.0 - MeasureText(button->label, FONT_SIZE)/2.0,
         position.y+ BUTTON_HEIGHT/2.0- FONT_SIZE/2.0, FONT_SIZE, button->fg_colour);
}

int button_pressed(struct button* button, Vector2 position) {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
        && CheckCollisionPointRec(GetMousePosition(), (Rectangle) {
            position.x,
            position.y,
            button->box.width,
            button->box.height,
        });
}

