/*
 * Helper functions and macros used during a game.
 */

#pragma once

#include "app_types.h"

#define PLAYER_TEXTURE "dragon.png"
#define LOAD_TEXTURE(png) LoadTexture("assets/sprites/" png) // png must be a string literal

#define PLAYER_X 100
#define JUMP_VELOCITY 150
#define GRAVITY (98.1 * 3)
#define TERMINAL_VELOCITY 200

#define FLOOR 55
#define CEILING (GetScreenHeight() - 25)
#define DEFAULT_OBSTACLE_CAP 10
#define SPAWN_TIME() (rand() % 5 + 1)
#define OBSTACLE_INITIAL_X (GetScreenWidth() - 50)
#define RAND_HEIGHT() (FLOOR + (rand() % (CEILING - FLOOR)))

#define BASE_SPAWN_TIME 3.0   
#define MIN_SPAWN_TIME 0.5     
#define SPAWN_SCALING 0.50    

#define BASE_SPEED 150.0       
#define SPEED_SCALING 10    

#define DOUBLE_SPAWN_TIME 30.0 
#define TRIPLE_SPAWN_TIME 60.0 

#define BASE_OBSTACLE_SIZE 30
#define OBSTACLE_SIZE_SCALING 0.1
#define MAX_OBSTACLE_SIZE 50

#define MODIFIER_TIME 5
#define MODIFIER_SIZE 15

#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define MIN(x, y) ((x) < (y) ? (x) : (y))

#define FONT_SIZE GetScreenWidth()*0.02
#define BUTTON_WIDTH MeasureText(button->label,FONT_SIZE)*1.5
#define BUTTON_HEIGHT  FONT_SIZE*1.5

// Sets game.next_spawn and game.next_obstacle
// If in infinite mode, sets a random next obstacle. Otherwise, parses the level file.
void set_next_obstacle(struct game* game, FILE* level);

// Initialise game elements e.g. obstacles vector, score, player. First obstacle depends on level.
void setup_game(struct game* game, FILE* level);

// Uninitialise game elements and move to death screen
void end_game(struct screen* screen, char* msg, FILE* level);

// Uninitialise game elements and move to win screen
void win_game(struct screen* screen, FILE* level);
