#pragma once


#include "raylib.h"
#include "vector.h"

#include <stddef.h>
#include <time.h>

struct player {
    float pos_x;
    float pos_y;
    int jumping;
    float jump_y;
    float velocity_y;
    Texture2D sprite;
};

struct obstacle {
    float pos_x;
    float pos_y;
    float width;
    float height;
    float speed;
};

struct game {
    vector(struct obstacle) obstacles;
    struct player player;
    float game_score;
    time_t next_spawn;
};
