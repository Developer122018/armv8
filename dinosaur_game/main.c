#include "lib/vector.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "lib/drawers.h"
#include "lib/app_types.h"

int main(void) {
    InitWindow(800, 450, "Dinosaur Game (Rawrr)");
    struct screen screen = { MENU, -1 };

    while (!WindowShouldClose()) {
        BeginDrawing();
        switch (screen.view) {
            case MENU:
                draw_menu(&screen);
                break;
            case DEATH_SCREEN:
                draw_death_screen(&screen);
                break;
            case LEVEL_SELECT:
                draw_level_selector(&screen);
                break;
            case GAME_SCREEN:
                draw_game(&screen);
                break;
        }
        EndDrawing();
    }


    srand(time(NULL));

    Texture2D player_sprite = LoadTexture("dragon.png");

    // Spawn between 1 and 10 seconds later.
    time_t next_spawn = time(NULL) + SPAWN_TIME();

    vector(struct obstacle) obstacles;
    int e = 0;
    init_vector(obstacles, 10, e, struct obstacle);

    if (e) {
        deinit_vector(obstacles);
        exit(1);
    }

    struct player player = {
        25,
        FLOOR,
        80,
        40,
        0,
        0,
        0,
        0,
        player_sprite
    };

    CloseWindow();

    return 0;
}
