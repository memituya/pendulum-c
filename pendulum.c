#include <stdio.h>
#include <math.h>
#include <raylib.h>

#define WIDTH 900
#define HEIGHT 600

void draw_pendulum(float l, Vector2 pos, float phi)
{
    Vector2 end = (Vector2){pos.x + l * sinf(phi), pos.y + l * cosf(phi)};
    DrawLineV(pos, end, WHITE);
}

int main(int argc, char *argv[])
{
    InitWindow(WIDTH, HEIGHT, "Double Pendulum");
    SetTargetFPS(60);

    Vector2 start_pos = (Vector2) {WIDTH/2, 0};
    while (!WindowShouldClose())
    {
        BeginDrawing();

        draw_pendulum(150.0f, start_pos, 0);
        EndDrawing();
    }

    return 0;
}
