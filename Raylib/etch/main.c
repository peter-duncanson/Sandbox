/*
The Interactive Etch-a-Sketch (Loop, Input, Primitives)

Goal: A dot that moves around the screen with WASD/Arrow keys and leaves a
permanent trail. Spacebar clears the canvas; number keys change the color.

What it teaches: InitWindow, SetTargetFPS, BeginDrawing / EndDrawing, 
IsKeyDown vs. IsKeyPressed, and how to persist state
(either by storing points in an array or drawing to a RenderTexture2D so 
you don't clear the buffer).

Win condition: You understand the difference between updating state and rendering it each frame.
*/
#include <raylib.h>

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Raylib Etch-a-Sketch");
    SetTargetFPS(60);

    // Offscreen canvas to hold the permanent drawing
    RenderTexture2D canvas = LoadRenderTexture(screenWidth, screenHeight);
    
    // Clear the canvas once at startup
    BeginTextureMode(canvas);
        ClearBackground(RAYWHITE);
    EndTextureMode();

    // Stylus state
    Vector2 pos = { (float)screenWidth / 2.0f, (float)screenHeight / 2.0f };
    float speed = 150.0f;
    float radius = 3.0f;
    Color brushColor = DARKGRAY;

    while (!WindowShouldClose())
    {
        // --- 1. UPDATE ---
        float dt = GetFrameTime();

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    pos.y -= speed * dt;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  pos.y += speed * dt;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  pos.x -= speed * dt;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) pos.x += speed * dt;

        // Clamp stylus to window bounds
        if (pos.x < radius) pos.x = radius;
        if (pos.x > screenWidth - radius) pos.x = screenWidth - radius;
        if (pos.y < radius) pos.y = radius;
        if (pos.y > screenHeight - radius) pos.y = screenHeight - radius;

        // Color switching (IsKeyPressed triggers once per tap)
        if (IsKeyPressed(KEY_ONE))   brushColor = DARKGRAY;
        if (IsKeyPressed(KEY_TWO))   brushColor = MAROON;
        if (IsKeyPressed(KEY_THREE)) brushColor = DARKGREEN;
        if (IsKeyPressed(KEY_FOUR))  brushColor = DARKBLUE;

        // Draw onto the persistent offscreen canvas
        BeginTextureMode(canvas);
            if (IsKeyPressed(KEY_SPACE))
            {
                ClearBackground(RAYWHITE);
            }
            DrawCircleV(pos, radius, brushColor);
        EndTextureMode();

        // --- 2. DRAW ---
        BeginDrawing();
            ClearBackground(RAYWHITE);

            // RenderTexture is flipped vertically in OpenGL, so source height is negative
            Rectangle src = { 0.0f, 0.0f, (float)canvas.texture.width, (float)-canvas.texture.height };
            DrawTextureRec(canvas.texture, src, (Vector2){ 0, 0 }, WHITE);

            // Draw a subtle crosshair/ring at the current stylus position (not baked into canvas)
            DrawCircleLinesV(pos, radius + 3.0f, BLACK);

            DrawText("WASD/Arrows: Draw | 1-4: Color | Space: Clear", 10, 10, 20, GRAY);
        EndDrawing();
    }

    // --- 3. CLEANUP ---
    UnloadRenderTexture(canvas);
    CloseWindow();

    return 0;
}
