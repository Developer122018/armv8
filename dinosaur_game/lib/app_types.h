/*
 * Data structures to represent the application state.
 */

#pragma once

#include "game_types.h"

#define VIRTUAL_W 800
#define VIRTUAL_H 450
#define LEVELS_DIR "assets/levels"

enum view { MENU, DEATH_SCREEN, LEVEL_SELECT, GAME_SCREEN, WIN_SCREEN };

struct score_board {
    float last_score;
    float high_score;
};

struct screen {
    enum view view;
    struct score_board score_board; // To be used in both the menu and death screen.
    int selected_level;
    struct game game;
    Font font;
};

struct level_display {
    char* display_name;
    char* filename;
};

struct background {
    Texture2D bg_layer1;
    Texture2D bg_layer2;
};

struct virtual_screen {
    float scale;
    float x_offset;
    float y_offset;
};

extern struct virtual_screen vs;
