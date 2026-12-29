#include <raylib.h>

#define WIDTH 800
#define HEIGHT 800


int main(void)
{
    InitWindow(WIDTH, HEIGHT, "tree");

    SetTargetFPS(60);


    Texture2D tree = LoadTexture("assets/tree.png");

    while (!WindowShouldClose()) {
        /*
        ------------------------------------------------------------------------
        --------- Update -------------------------------------------------------
        */
        

        /*
        ------------------------------------------------------------------------
        --------- Draw ---------------------------------------------------------
        */
        BeginDrawing();
        ClearBackground(BLACK);
        



        EndDrawing();

    }

    return 0;
}
