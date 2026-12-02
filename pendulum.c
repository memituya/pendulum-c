#include <stdio.h>
#include <math.h>
#include <raylib.h>

#define WIDTH 900
#define HEIGHT 600

#define MASS_RADIUS 20
#define LINE_THICKNESS 4
#define L1 250
#define L2 250

Vector2 s = (Vector2) {WIDTH/2, 0};

void draw_pendulum(float l, Vector2 pos, float phi)
{
    Vector2 end = (Vector2){pos.x + l * sinf(phi), pos.y + l * cosf(phi)};
    DrawLineEx(pos, end, LINE_THICKNESS, WHITE);
    DrawCircleV(end, MASS_RADIUS, RED);
}

void draw_double_pendulum(Vector2 pos, float phi1, float phi2, float l1, float l2)
{
    Vector2 mass_end = (Vector2){pos.x + l1 * sinf(phi1), pos.y + l1 * cosf(phi1)};
    // draw second pendulum first
    draw_pendulum(l1, mass_end, phi2);
    // draw first pendulum after
    draw_pendulum(l1, pos, phi1);
}

int main(int argc, char *argv[])
{
    InitWindow(WIDTH, HEIGHT, "Double Pendulum");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        draw_double_pendulum(s, 50*DEG2RAD, -30*DEG2RAD, L1, L2);
        EndDrawing();
    }

    return 0;
}
