#include "../lib/buttons.h"

#include "raylib.h"
#include "../lib/game.h"


struct button to_menu = { "Go To Menu", (struct dimensions) { 0, 0 }, BLUE, WHITE };
struct button to_game = { "Start Game", (struct dimensions) { 0, 0 }, BLUE, WHITE };

void draw_button(struct button* button, Vector2 position) {

    //set new button height and width depending on new screen size
    button->box.height = button_height;
    button->box.width = button_width;
    DrawRectangle(position.x, position.y, button_width, button_height, button->bg_colour);
    DrawText(button->label, position.x+button_width/2.0 - MeasureText(button->label, font_size)/2.0,
         position.y+ button_height/2.0- font_size/2.0, font_size, button->fg_colour);
 }

