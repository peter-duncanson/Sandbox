#include <raylib.h>
#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAX_PROJECTILES 10


float time = 0;
volatile double angle = 80.0;
double init_vel = 8.6;
double wind_vel = 0.0;
int save_angle;

typedef struct {
    Vector2 pos;
    Vector2 v_init;
    bool fired;
    bool landed;
} Projectile;

Vector2 fired[MAX_PROJECTILES];
int num_fired = 0;

void update_angle(void)
{
    angle += (float)(GetMouseWheelMove());
    if (angle > 90) {
        angle = 0;
    }
    if (angle < 0) {
        angle = 90;
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "test");
    SetTargetFPS(60);

    RenderTexture2D canvas = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);

    BeginTextureMode(canvas);
    ClearBackground(WHITE);
    EndTextureMode();
    // int wind_vel = GetRandomValue(0, 3);
    int wind_vel = 0;

    // Vector2 proj_a_pos = { 0, 500 };
    // Vector2 proj_b_pos = { 0, 0 };
    // Vector2 tank_a_pos = { 0, 0 };
    // Vector2 tank_b_pos = { 0, 0 };

    Projectile proj_a = {
        .pos = (Vector2){ 5, 550 },
        .v_init = (Vector2){ (cos(angle * DEG2RAD) * init_vel), (sin(angle * DEG2RAD) * init_vel) }
    };

    Vector2 keep = { 600, 600 };

    while (!WindowShouldClose())
    {
        // --- 1. UPDATE ---
        if (!proj_a.fired) {
            update_angle();

        }

        if (IsKeyPressed(KEY_SPACE)) {
            proj_a.v_init = (Vector2){ (cos(angle * DEG2RAD) * init_vel), (sin(angle * DEG2RAD) * init_vel) };
            proj_a.fired = true;
        }

        if (proj_a.fired) {
            proj_a.pos.x += ((proj_a.v_init.x - wind_vel) * time);
            proj_a.pos.y -= (((proj_a.v_init.y - wind_vel) * time) - (4.9f * time * time));
            time += 0.016666667;
            if (proj_a.pos.y > 550) {
                keep.x = proj_a.pos.x;
                keep.y = 550;
                time = 0;
                proj_a.pos.y = 550;
                proj_a.pos.x = 5;
                proj_a.fired = false;
                save_angle = angle;
                // wind_vel = GetRandomValue(0, 3);
            }
        }

        // --- 2. DRAW ---
        BeginDrawing();
        ClearBackground(BLACK);
        // DrawText(Format("x: %d\ny: %d", pos))
        // DrawRectangleV(proj_a.pos, (Vector2){ 5, 5 }, WHITE);
        DrawCircleV(proj_a.pos, 5.0f, WHITE);

        // for (int i = 0; i < num_fired; i++) {
        //     DrawRectangleV(fired[i], (Vector2){ 5, 5 }, WHITE);
        // }
        // DrawCircleV();
        // DrawRectangleV(keep, (Vector2){ 5, 5 }, RED);
        DrawCircleV(keep, 5.0f, RED);
        DrawText(TextFormat("%d", save_angle), keep.x + 7, keep.y - 7, 10, WHITE);
        DrawRectangle(0, 555, SCREEN_WIDTH, 45, GREEN);

        DrawText(TextFormat("Angle %0.0lf", angle), 10, 10, 20, WHITE);
        DrawText(TextFormat("Wind  %d", wind_vel), 10, 35, 20, WHITE);

        EndDrawing();
    }

    // --- 3. CLEANUP ---
    UnloadRenderTexture(canvas);
    CloseWindow();

    return 0;

    return 0;
}
