#pragma once

#include "game_types.h"

enum view { MENU, DEATH_SCREEN, LEVEL_SELECT, GAME_SCREEN };

struct score_board {
    float last_score;
    float high_score;
};

union data {
    struct score_board score_board; // To be used in both the menu and death screen.
    int selected_level;
    struct game game;
};

struct screen {
    enum view view;
    union data data;
};
