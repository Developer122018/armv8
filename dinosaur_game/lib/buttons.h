/*
 * Implements a button UI component.
 */

#pragma once

#include "raylib.h"

#define BUTTON_WIDTH (MeasureText(button->label,FONT_SIZE) * 1.5)
#define BUTTON_HEIGHT (FONT_SIZE * 1.5)
#define BUTTON_X (position.x - button->box.width / 2)
#define BUTTON_Y (position.y - button->box.height / 2)

struct dimensions {
    int width;
    int height;
};

struct button {
    char* label;
    //int font_size;
    struct dimensions box;
    Color bg_colour;
    Color fg_colour;
};

extern struct button to_menu;
extern struct button to_game;
extern struct button to_infinite;
extern struct button to_lev1;
extern struct button to_lev2;
extern struct button to_lev3;

void draw_button(struct button* button, Vector2 position);
int button_pressed(struct button* button, Vector2 position);
