/*
 * Functions to draw the screens that the user might see in the app.
 */

#pragma once

#include "app_types.h"

#define TITLE_SIZE 50

#define COLOUR_BG (Color){ 232, 224, 243,255 }
#define COLOUR_BG_WIN (Color){ 205, 240, 225,255 }
#define COLOUR_BG_LOSE (Color){ 250, 215, 220,255 }
#define COLOUR_WIN_ACCENT  (Color){ 55,150, 110, 255 }
#define COLOUR_LOSE_ACCENT (Color){ 180,45, 70, 255 }

#define COLOUR_TEXT (Color){45, 35, 65, 255 }
#define COLOUR_ACCENT (Color){ 205, 193, 225, 255 }
#define COLOUR_PLAYER (Color){ 235, 60, 150, 255 }
#define COLOUR_OBSTACLE (Color){ 45,35, 65, 255 }
#define COLOUR_MODIFIER (Color){ 245, 180,50, 255}

void draw_menu(struct screen* screen);
void draw_death_screen(struct screen* screen, FILE* level, FILE* score_file);
void draw_level_selector(struct screen* screen, FILE** level_ptr);
void draw_game(struct screen* screen, FILE* level, struct background* bg);
void draw_win_screen(struct screen* screen);
