/*
 * Data structures to store information about a game.
 */

#pragma once

#include "raylib.h"
#include "vector.h"

#include <stddef.h>
#include <time.h>

struct player {
    float pos_x;
    float pos_y;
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
    float game_score;
    time_t next_spawn;
    time_t start_time;
};
