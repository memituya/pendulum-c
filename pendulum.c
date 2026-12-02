#include <stdio.h>
#include <math.h>
#include <raylib.h>

#define WIDTH 900
#define HEIGHT 600

#define MASS_RADIUS 20
#define LINE_THICKNESS 4
#define L1 250

void draw_pendulum(float l, Vector2 pos, float phi)
{
    Vector2 end = (Vector2){pos.x + l * sinf(phi), pos.y + l * cosf(phi)};
    DrawLineEx(pos, end, LINE_THICKNESS, WHITE);
    DrawCircleV(end, MASS_RADIUS, RED);
}

int main(int argc, char *argv[])
{
    InitWindow(WIDTH, HEIGHT, "Double Pendulum");
    SetTargetFPS(60);

    Vector2 start_pos = (Vector2) {WIDTH/2, 0};
    while (!WindowShouldClose())
    {
        BeginDrawing();

        draw_pendulum(L1, start_pos, 18*DEG2RAD);
        EndDrawing();
    }

    return 0;
}
