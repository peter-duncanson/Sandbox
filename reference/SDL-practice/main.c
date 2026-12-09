#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 320
#define HEIGHT 200

uint32_t framebuffer[WIDTH * HEIGHT];

int main(void)
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "SDL Framebuffer",
        WIDTH * 4,
        HEIGHT * 4,
        0
    );

    renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_XRGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH,
        HEIGHT
    );

    SDL_SetTextureScaleMode(
        texture,
        SDL_SCALEMODE_NEAREST
    );
    
    uint8_t run = 1;

    while (run) {
        // poll system events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                run = 0;
            }
        }

        // here we can manipulate and change the framebuffer
        framebuffer[0] = 0x00FF00;
        framebuffer[WIDTH * HEIGHT - 1] = 0x0000FF;
        framebuffer[16500] = 0xFF0000;
        
        // copy the contents of the framebuffer to the texture
        SDL_UpdateTexture(
            texture,
            NULL,
            framebuffer,
            WIDTH * sizeof(uint32_t) // pitch is width of texture in bytes
        );

        // display window and renderer
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }
    
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return EXIT_SUCCESS;
}

// SDL_Init(SDL_INIT_VIDEO);
//
//
// // create a framebuffer
// uint32_t framebuffer[320 * 200];
//
// // can manipulate the framebuffer as we wish
// framebuffer[0] = 0x00FF00;
//
// // update the SDL texture with the framebuffer contents
// SDL_UpdateTexture(texture, framebuffer);
//
// // Display the framebuffer inside the renderer
// SDL_RenderClear(renderer);
// SDL_RenderTexture(renderer, texture);
// SDL_RenderPresent(renderer);
