/*
 * Helper functions and macros used during a game.
 */

#pragma once

#include "app_types.h"

#define PLAYER_TEXTURE "res/dragon.png"
#define PLAYER_X 100
#define JUMP_VELOCITY 150
#define GRAVITY (98.1 * 3)
#define TERMINAL_VELOCITY 200

#define FLOOR 55
#define CEILING (GetScreenHeight() - 25)
#define DEFAULT_OBSTACLE_CAP 10
#define SPAWN_TIME() (rand() % 5 + 1)
#define RAND_HEIGHT() (FLOOR + (rand() % (CEILING - FLOOR)))

#define BASE_SPAWN_TIME 3.0   
#define MIN_SPAWN_TIME 0.5     
#define SPAWN_SCALING 0.50    

#define BASE_SPEED 150.0       
#define SPEED_SCALING 10    

#define DOUBLE_SPAWN_TIME 30.0 
#define TRIPLE_SPAWN_TIME 60.0 

#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define MIN(x, y) ((x) < (y) ? (x) : (y))

void setup_game(struct game* game);
void kill_player(struct screen* screen);
