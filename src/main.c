#include <SDL.h>
#include "rasterizer.h"

#define WIDTH 800
#define HEIGHT 600

int main(void)
{

    Vertex v0 = {100, 100, 1.0, 0.0, 0.0}; // Red
    Vertex v1 = {400, 100, 0.0, 1.0, 0.0}; // Green
    Vertex v2 = {250, 400, 0.0, 0.0, 1.0}; // Blue

    FrameBuffer buff = createFrameBuffer(800, 600);

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window =
        SDL_CreateWindow(
            "Rasterizer",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WIDTH,
            HEIGHT,
            0);

    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, 0);

    // Texture that we stream pixels into
    SDL_Texture *texture =
        SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGB24,
            SDL_TEXTUREACCESS_STREAMING,
            WIDTH,
            HEIGHT);

    // ---- YOUR PIXEL BUFFER ----
    // uint32_t buffer[WIDTH * HEIGHT];

    // Example: fill black
    // for (int i = 0; i < WIDTH * HEIGHT; i++)
    //  buffer[i] = 0xFF009999;

    _Bool running = 1;
    SDL_Event event;

    while (running)
    {

        while (SDL_PollEvent(&event))
            if (event.type == SDL_QUIT)
                running = 0;

        //memset(buff.data, 0, WIDTH * HEIGHT * 3);   
        RasterizeTriangle(&buff, v0, v1, v2);

        // Upload CPU buffer → GPU texture
        SDL_UpdateTexture(
            texture,
            NULL,
            buff.data,
            WIDTH * 3);

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}