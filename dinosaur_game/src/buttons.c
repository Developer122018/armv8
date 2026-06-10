#include "../lib/buttons.h"

#include "raylib.h"

struct button to_menu = { "Go To Menu", 12, (struct dimensions) { 100, 20 }, BLUE, WHITE };
struct button to_game = { "Start Game", 12, (struct dimensions) { 100, 20 }, BLUE, WHITE };

void draw_button(struct button* button, Vector2 position) {
     DrawRectangle(position.x, position.y, button->box.width, button->box.height, button->bg_colour);
     DrawText(button->label, position.x, position.y, button->font_size, button->fg_colour);
 }
