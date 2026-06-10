#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vector.h"

#define JUMP_VELOCITY 150
#define GRAVITY (98.1 * 3)

#define FLOOR 55
#define CEILING (GetScreenHeight() - 25)
#define SPAWN_TIME() (rand() % 5 + 1)
#define RAND_HEIGHT() (FLOOR + (rand() % (CEILING - FLOOR)))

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

int main(void) {
    InitWindow(800, 450, "Dinosaur Game (Rawrr)");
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

    Texture2D dragon = LoadTexture("dragon.png");

    struct player p = { 25, FLOOR, 80, 40, 0, 0, 0 ,0, dragon};
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(LIGHTGRAY);
            //DrawRectangle(p.pos_x, GetScreenHeight() - p.pos_y, p.width, p.height, RED);

            float targetRotation = p.velocity_y * -0.25;
            if (targetRotation > 45.0) targetRotation = 45.0;
            if (targetRotation < -45.0) targetRotation = -45.0;

            Rectangle pSource = { 0.0, 0.0, (float)p.sprite.width, (float)p.sprite.height };

            Rectangle pDest = { 
                p.pos_x + (p.width / 2.0), 
                GetScreenHeight() - p.pos_y, 
                p.width, 
                p.height 
            };

            Vector2 pOrigin = { p.width / 2.0, p.height / 2.0 };

            DrawTexturePro(p.sprite, pSource, pDest, pOrigin, targetRotation, WHITE);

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
                    obstacles.data[i].pos_x <= p.pos_x + p.width
                    && obstacles.data[i].pos_x + obstacles.data[i].width >= p.pos_x
                    && obstacles.data[i].pos_y <= p.pos_y + p.height
                    && obstacles.data[i].pos_y + obstacles.data[i].height >= p.pos_y
                ) {
                    printf("Collided\n");
                    obstacles.length = 0; // Void all obstacles.
                }
            }

            if (IsKeyDown(KEY_SPACE)) {
                p.jumping = 1;
                //p.jump_time = 0;
                //p.jump_y = p.pos_y;
                p.velocity_y = JUMP_VELOCITY;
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

            if (p.jumping) {
                //p.jump_time += GetFrameTime();
                //p.pos_y = p.jump_y + JUMP_VELOCITY * p.jump_time + 0.5 * -GRAVITY * p.jump_time * p.jump_time;
                // v = u + at
                p.velocity_y -= GRAVITY * GetFrameTime();
                // s = vt
                p.pos_y += p.velocity_y * GetFrameTime();

                if (p.pos_y <= FLOOR || p.pos_y >= CEILING) {
                    p.pos_y = FLOOR;
                    p.jumping = 0;
                    p.velocity_y =0;
                }
            }
        EndDrawing();
    }

    UnloadTexture(dragon);
    CloseWindow();

    return 0;
}
