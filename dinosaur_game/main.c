#include "raylib.h"

#define JUMP_VELOCITY 250
#define GRAVITY (98.1 * 3)

struct player {
    float posX;
    float posY;
    float floor;
    float width;
    float height;
    int jumping;
    float jump_time;
};

int main(void) {
    InitWindow(800, 450, "raylib example - basic window");
    struct player p = { 25, 55, 55, 30, 30, 0, 0 };

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(LIGHTGRAY);
            DrawRectangle(p.posX, GetScreenHeight() - p.posY, p.width, p.height, RED);

            if (IsKeyPressed(KEY_SPACE)) {
                p.jumping = 1;
            }

            if (p.jumping) {
                p.jump_time += GetFrameTime();
                p.posY = p.floor + JUMP_VELOCITY * p.jump_time + 0.5 * -GRAVITY * p.jump_time * p.jump_time;

                if (p.posY <= p.floor) {
                    p.posY = p.floor;
                    p.jumping = 0;
                    p.jump_time = 0;
                }
            }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
