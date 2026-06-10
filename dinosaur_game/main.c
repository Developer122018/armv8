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

    // Spawn between 1 and 10 seconds later.
    time_t next_spawn = time(NULL) + SPAWN_TIME();

    vector(struct obstacle) obstacles;
    int e = 0;
    init_vector(obstacles, 10, e, struct obstacle);

    if (e) {
        deinit_vector(obstacles);
        exit(1);
    }

    Texture2D player_sprite = LoadTexture("dragon.png");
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
    while (!WindowShouldClose()) {
        ClearBackground(LIGHTGRAY);
        //DrawRectangle(p.pos_x, GetScreenHeight() - p.pos_y, p.width, p.height, RED);

        float targetRotation = player.velocity_y * -0.25;
        if (targetRotation > 45.0) targetRotation = 45.0;
        if (targetRotation < -45.0) targetRotation = -45.0;

        Rectangle pSource = { 0.0, 0.0, (float)player.sprite.width, (float)player.sprite.height };

        Rectangle pDest = {
            player.pos_x + (player.width / 2.0),
            GetScreenHeight() - player.pos_y,
            player.width,
            player.height
        };

        Vector2 pOrigin = { player.width / 2.0, player.height / 2.0 };

        DrawTexturePro(player.sprite, pSource, pDest, pOrigin, targetRotation, WHITE);

        for (int i = 0; i < obstacles.length; i++) {
            obstacles.data[i].pos_x -= obstacles.data[i].speed * GetFrameTime();

            DrawRectangle(
                obstacles.data[i].pos_x,
                GetScreenHeight() - obstacles.data[i].pos_y,
                obstacles.data[i].width,
                obstacles.data[i].height,
                GREEN
            );

            if (obstacles.data[i].pos_x < -obstacles.data[i].width) {
                // Delete an obstacle by shifting every item next item left.
                for (int j = i; j < obstacles.length - 1; j++) {
                    obstacles.data[j] = obstacles.data[j + 1];
                }
                obstacles.length--;
            }

            if (
                obstacles.data[i].pos_x <= player.pos_x + player.width
                && obstacles.data[i].pos_x + obstacles.data[i].width >= player.pos_x
                && obstacles.data[i].pos_y <= player.pos_y + player.height
                && obstacles.data[i].pos_y + obstacles.data[i].height >= player.pos_y
            ) {
                printf("Collided\n");
                obstacles.length = 0; // Void all obstacles.
            }
        }

        if (IsKeyDown(KEY_SPACE)) {
            player.jumping = 1;
            //p.jump_time = 0;
            //p.jump_y = p.pos_y;
            player.velocity_y = JUMP_VELOCITY;
        }

        if (time(NULL) > next_spawn) {
            next_spawn += SPAWN_TIME();
            int rand_y = RAND_HEIGHT();
            struct obstacle obs = { GetScreenWidth() - 50, rand_y, 30, 30, 150 };
            push(obstacles, obs, e);
            if (e) {
                deinit_vector(obstacles);
                exit(1);
            }
            printf("%lu\n", obstacles.length);
        }

        if (player.jumping) {
            //p.jump_time += GetFrameTime();
            //p.pos_y = p.jump_y + JUMP_VELOCITY * p.jump_time + 0.5 * -GRAVITY * p.jump_time * p.jump_time;
            // v = u + at
            player.velocity_y -= GRAVITY * GetFrameTime();
            // s = vt
            player.pos_y += player.velocity_y * GetFrameTime();

            if (player.pos_y <= FLOOR || player.pos_y >= CEILING) {
                player.pos_y = FLOOR;
                player.jumping = 0;
                player.velocity_y =0;
            }
        }

    }

    UnloadTexture(player_sprite);
    CloseWindow();

    return 0;
}
