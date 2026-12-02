#include <stdio.h>
#include <math.h>
#include <raylib.h>

#define WIDTH 900
#define HEIGHT 600

#define MASS_RADIUS 20
#define LINE_THICKNESS 4
#define L1 250
#define L2 250
#define G 1

float l1,l2,phi1,phi2,phi1_d,phi2_d,phi1_dd,phi2_dd,m1,m2;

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

void tick_acceleration()
{
    phi1_dd = (-G*(2*m1+m2)*sinf(phi1) - m2*G*sinf(phi1-2*phi2) - 2*sinf(phi1-phi2)*m2*(phi2_d*phi2_d*l2 + phi1_d*phi1_d*l1*cosf(phi1-phi2))) / (l1 * (2*m1+m2-m2*cosf(2*phi1-2*phi2)));
    phi2_dd = 2*sinf(phi1-phi2)*(phi1_d*phi1_d*l1*(m1+m2) + G*(m1+m2)*cos(phi1) + phi2_d*phi2_d*l1*m2*cosf(phi1-phi2)) / (l2 * (2*m1+m2-m2*cosf(2*phi1-2*phi2)));

    // angular velocity
    phi1_d += phi1_dd;
    phi2_d += phi2_dd;

    // angle itself
    phi1 += phi1_d;
    phi2 += phi2_d;
}

int main(int argc, char *argv[])
{
    InitWindow(WIDTH, HEIGHT, "Double Pendulum");
    SetTargetFPS(60);
    l1 = L1;
    l2 = L2;
    phi1 = GetRandomValue(-90, 90)*DEG2RAD;
    phi2 = GetRandomValue(-90, 90)*DEG2RAD;
    phi1_d = 0;
    phi2_d = 0;
    m1 = 1;
    m2 = 1;

    while (!WindowShouldClose())
    {
        tick_acceleration();
        BeginDrawing();
        ClearBackground(BLACK);
        draw_double_pendulum(s, phi1, phi2, l1, l2);
        EndDrawing();
    }

    return 0;
}
