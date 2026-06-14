/*
 * Functions to draw the screens that the user might see in the app.
 */

#pragma once

#include "app_types.h"

void draw_menu(struct screen* screen);
void draw_death_screen(struct screen* screen);
void draw_level_selector(struct screen* screen, FILE** level_ptr);
void draw_game(struct screen* screen, FILE* level);
void draw_win_screen(struct screen* screen);
