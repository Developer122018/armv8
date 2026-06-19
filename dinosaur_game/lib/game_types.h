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
    Texture2D sprites[3];   
    int current_frame;      
    float frame_timer;    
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
    time_t start_time;
    time_t next_spawn;
    struct obstacle next_obstacle[3];
    int next_obstacle_count; // TODO to fix merge conflict, is there a better solution?
    int extra_lives;
    obstacle_vec modifiers;
    time_t next_modifier_spawn;
};
