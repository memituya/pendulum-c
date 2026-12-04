#include <math.h>
#include <string.h>
#include <time.h>
#include <raylib.h>

#define WIDTH 900
#define HEIGHT 600

#define MASS_RADIUS 20
#define LINE_THICKNESS 4
#define L1 250
#define L2 200
#define G 1900
#define TRACE_LEN 100
#define TRACE_THICKNESS 4

int current_trace_length = 0;
Vector2 trace[TRACE_LEN];

float l1,l2,theta1,theta2,theta1_d,theta2_d,theta1_dd,theta2_dd,m1,m2;

Vector2 s = (Vector2) {WIDTH/2, 0};

Vector2 get_end(Vector2 start, float l, float theta) {
    return (Vector2){start.x + l * sinf(theta), start.y + l * cosf(theta)};
}

void setup_values() {
    SetRandomSeed(time(NULL));
    l1 = L1;
    l2 = L2;
    theta1 = GetRandomValue(0, 360)*DEG2RAD;
    theta2 = GetRandomValue(0, 360)*DEG2RAD;
    theta1_d = 0;
    theta2_d = 0;
    m1 = 1;
    m2 = 1;
}

void draw_pendulum(float l, Vector2 pos, float theta)
{
    Vector2 end = get_end(pos, l, theta);
    DrawLineEx(pos, end, LINE_THICKNESS, WHITE);
    DrawCircleV(end, MASS_RADIUS, RED);
}

void draw_double_pendulum(Vector2 pos, float theta1, float theta2, float l1, float l2)
{
    Vector2 end_l1 = get_end(pos, l1, theta1);
    // draw second pendulum first
    draw_pendulum(l2, end_l1, theta2);
    // draw first pendulum after
    draw_pendulum(l1, pos, theta1);

    // draw the trace
    Vector2 end_l2 = get_end(end_l1, l2, theta2);

    if (current_trace_length < TRACE_LEN) current_trace_length++;
    Vector2 trace_copy[TRACE_LEN];
    memcpy(trace_copy, trace, TRACE_LEN*sizeof(Vector2));

    for (int i = 1; i < current_trace_length; ++i) {
        trace[i] = trace_copy[i-1];
    }
    trace[0] = end_l2;

    Color color = RED;
    for (int i = 0; i < current_trace_length; i++) {
        color.a = (unsigned char) ((float) 0xFF * (1 - (float) i / (float)current_trace_length));
        DrawRectangleV(trace[i], (Vector2){TRACE_THICKNESS, TRACE_THICKNESS}, color);
    }

}

void tick_acceleration(float dt)
{
    theta1_dd = (-G*(2*m1+m2)*sinf(theta1) - m2*G*sinf(theta1-2*theta2) - 2*sinf(theta1-theta2)*m2*(theta2_d*theta2_d*l2 + theta1_d*theta1_d*l1*cosf(theta1-theta2))) / (l1 * (2*m1+m2-m2*cosf(2*theta1-2*theta2)));
    theta2_dd = 2*sinf(theta1-theta2)*(theta1_d*theta1_d*l1*(m1+m2) + G*(m1+m2)*cos(theta1) + theta2_d*theta2_d*l1*m2*cosf(theta1-theta2)) / (l2 * (2*m1+m2-m2*cosf(2*theta1-2*theta2)));

    // angular velocity
    theta1_d += theta1_dd * dt;
    theta2_d += theta2_dd * dt;

    // angle itself
    theta1 += theta1_d * dt;
    theta2 += theta2_d * dt;
}

int main(int argc, char *argv[])
{
    InitWindow(WIDTH, HEIGHT, "Double Pendulum");
    SetTargetFPS(60);
    setup_values();

    while (!WindowShouldClose())
    {
        tick_acceleration(GetFrameTime());
        if (IsKeyPressed(KEY_SPACE)) setup_values();
        BeginDrawing();
        ClearBackground(BLACK);
        draw_double_pendulum(s, theta1, theta2, l1, l2);
        EndDrawing();
    }

    return 0;
}
