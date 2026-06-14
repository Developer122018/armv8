#include "../lib/buttons.h"

#include "raylib.h"
#include "../lib/game.h"


struct button to_menu = { "Go To Menu", (struct dimensions) { 0, 0 }, BLUE, WHITE };
struct button to_game = { "Start Game", (struct dimensions) { 0, 0 }, BLUE, WHITE };
struct button to_infinite = { "Infinite", (struct dimensions) { 0, 0 }, BLUE, WHITE };
struct button to_lev1 = { "Level 1", (struct dimensions) { 0, 0 }, BLUE, WHITE };
struct button to_lev2 = { "Level 2", (struct dimensions) { 0, 0 }, BLUE, WHITE };
struct button to_lev3 = { "Level 3", (struct dimensions) { 0, 0 }, BLUE, WHITE };


void draw_button(struct button* button, Vector2 position) {

    //set new button height and width depending on new screen size
    button->box.height = button_height;
    button->box.width = button_width;
    DrawRectangle(position.x, position.y, button_width, button_height, button->bg_colour);
    DrawText(button->label, position.x+button_width/2.0 - MeasureText(button->label, font_size)/2.0,
         position.y+ button_height/2.0- font_size/2.0, font_size, button->fg_colour);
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

