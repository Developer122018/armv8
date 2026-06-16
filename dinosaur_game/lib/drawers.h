/*
 * Functions to draw the screens that the user might see in the app.
 */

#pragma once

#include "app_types.h"

#define TITLE_SIZE 50

#define COLOUR_BG (Color){ 22,  22, 30, 255 }
#define COLOUR_LOSE (Color){ 153, 0, 0, 255 }
#define COLOUR_PLAYER (Color){ 255,0, 127, 255 }
#define COLOUR_OBSTACLE (Color){0, 242, 254, 255 }
#define COLOUR_ACCENT (Color){ 157,0, 255, 255 }
#define COLOUR_TEXT (Color){ 240, 240, 245, 255 }
#define COLOUR_BG_WIN (Color){ 63, 122, 77, 255 }

void draw_menu(struct screen* screen);
void draw_death_screen(struct screen* screen);
void draw_level_selector(struct screen* screen, FILE** level_ptr);
void draw_game(struct screen* screen, FILE* level, struct background* bg);
void draw_win_screen(struct screen* screen);
