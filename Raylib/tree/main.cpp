#include <raylib.h>

#define WIDTH 800
#define HEIGHT 600

using namespace std;


int main(void)
{
    InitWindow(WIDTH, HEIGHT, "tree");

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // Update


        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        EndDrawing();
    }
    
    CloseWindow();

    return 0;
}
