#pragma once

#include "raylib.h"
#include "vector.h"

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

struct player {
    float pos_x;
    float pos_y;
    bool jumping;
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

typedef vector(struct obstacle) obstacle_vec;

struct game {
    obstacle_vec obstacles;
    struct player player;
    float score;
    time_t next_spawn;
    struct obstacle next_obstacle;
};
