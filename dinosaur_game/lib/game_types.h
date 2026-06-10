#pragma once

#include "raylib.h"
#include <stddef.h>

struct player {
    float pos_x;
    float pos_y;
    float width;
    float height;
    int jumping;
    float jump_y;
    float jump_time;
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

struct obstacles {
    struct obstacle* data;
    size_t capacity;
    size_t length;
};

struct game {
    struct obstacles obstacles;
    struct player player;
    float game_score;
};
