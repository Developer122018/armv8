/*
 * Implements a button UI component.
 */

#pragma once

#include "raylib.h"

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

void draw_button(struct button* button, Vector2 position);
