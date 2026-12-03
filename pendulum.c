#include <math.h>
#include <string.h>
#include <raylib.h>

#define WIDTH 900
#define HEIGHT 600

#define MASS_RADIUS 20
#define LINE_THICKNESS 4
#define L1 250
#define L2 250
#define G 1000
#define TRACE_LEN 1000
#define TRACE_THICKNESS 4

int current_trace_length = 0;
Vector2 trace[TRACE_LEN];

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
    Vector2 end_l1 = (Vector2){pos.x + l1 * sinf(phi1), pos.y + l1 * cosf(phi1)};
    // draw second pendulum first
    draw_pendulum(l1, end_l1, phi2);
    // draw first pendulum after
    draw_pendulum(l1, pos, phi1);

    // draw the trace
    Vector2 end_l2 = (Vector2){pos.x + l2 * sinf(phi2), pos.y + l2 * cosf(phi2)};

    if (current_trace_length < TRACE_LEN) current_trace_length++;
    Vector2 trace_copy[TRACE_LEN];
    memcpy(trace_copy, trace, TRACE_LEN*sizeof(Vector2));

    for (int i = 1; i < current_trace_length; ++i) {
        trace[i] = trace_copy[i-1];
    }
    trace[0] = end_l2;

    for (int i = 0; i < current_trace_length; i++) {
        DrawRectangleV(trace[i], (Vector2){TRACE_THICKNESS, TRACE_THICKNESS}, RED);
    }

}

void tick_acceleration(float dt)
{
    phi1_dd = (-G*(2*m1+m2)*sinf(phi1) - m2*G*sinf(phi1-2*phi2) - 2*sinf(phi1-phi2)*m2*(phi2_d*phi2_d*l2 + phi1_d*phi1_d*l1*cosf(phi1-phi2))) / (l1 * (2*m1+m2-m2*cosf(2*phi1-2*phi2)));
    phi2_dd = 2*sinf(phi1-phi2)*(phi1_d*phi1_d*l1*(m1+m2) + G*(m1+m2)*cos(phi1) + phi2_d*phi2_d*l1*m2*cosf(phi1-phi2)) / (l2 * (2*m1+m2-m2*cosf(2*phi1-2*phi2)));

    // angular velocity
    phi1_d += phi1_dd * dt;
    phi2_d += phi2_dd * dt;

    // angle itself
    phi1 += phi1_d * dt;
    phi2 += phi2_d * dt;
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
        tick_acceleration(GetFrameTime());
        BeginDrawing();
        ClearBackground(BLACK);
        draw_double_pendulum(s, phi1, phi2, l1, l2);
        EndDrawing();
    }

    return 0;
}
