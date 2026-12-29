#include <raylib.h>

#define WIDTH 800
#define HEIGHT 800



int main(void)
{
    float posx = 0;
    float posy = 0;

    InitWindow(WIDTH, HEIGHT, "hello");
    SetTargetFPS(60);

    Texture2D sprite = LoadTexture("assets/tree.png");

    while (!WindowShouldClose()) {
        posx++;
        posy++;

        if (posx > WIDTH) {
            posx = 0;
        }
        if (posy > HEIGHT) {
            posy = 0;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexture(sprite, posx, posy, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
