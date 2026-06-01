#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vector.h"

#define JUMP_VELOCITY 250
#define GRAVITY (98.1 * 3)

#define FLOOR 55
#define CEILING (GetScreenHeight() - 25)

struct player {
    float pos_x;
    float pos_y;
    float width;
    float height;
    int jumping;
    float jump_y;
    float jump_time;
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
    time_t next_spawn = time(NULL) + rand() % 10 + 1;

    vector(struct obstacle) obstacles;
    int e = 0;
    init_vector(obstacles, 10, e, struct obstacle);

    if (e) {
        deinit_vector(obstacles);
        exit(1);
    }

    struct player p = { 25, FLOOR, 30, 30, 0, 0, 0 };
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(LIGHTGRAY);
            DrawRectangle(p.pos_x, GetScreenHeight() - p.pos_y, p.width, p.height, RED);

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
                    for (int i = 0; i < obstacles.length; i++) {
                        // TODO
                    }
                    struct obstacle temp = obstacles.data[i];
                    obstacles.data[i] = obstacles.data[obstacles.length - 1];
                    obstacles.data[obstacles.length - 1] = temp;
                    obstacles.length--;
                }
            }

            // 1 2 3 4

            if (IsKeyPressed(KEY_SPACE)) {
                p.jumping = 1;
                p.jump_time = 0;
                p.jump_y = p.pos_y;
            }

            if (time(NULL) > next_spawn) {
                next_spawn += rand() % 10 + 1;
                struct obstacle obs = { GetScreenWidth() - 50, FLOOR, 30, 30, 10 };
                push(obstacles, obs, e);
                if (e) {
                    deinit_vector(obstacles);
                    exit(1);
                }
            }

            if (p.jumping) {
                p.jump_time += GetFrameTime();
                p.pos_y = p.jump_y + JUMP_VELOCITY * p.jump_time + 0.5 * -GRAVITY * p.jump_time * p.jump_time;

                if (p.pos_y <= FLOOR || p.pos_y >= CEILING) {
                    p.pos_y = FLOOR;
                    p.jumping = 0;
                }
            }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
