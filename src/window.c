#include "window.h"

int InitializeWindow(WindowData *windowData, int width, int height)
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window =
        SDL_CreateWindow(
            "Rasterizer",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            0);

    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, 0);

    // Texture that we stream pixels into
    SDL_Texture *texture =
        SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGB24,
            SDL_TEXTUREACCESS_STREAMING,
            width,
            height);

    windowData->window = window;
    windowData->renderer = renderer;
    windowData->texture = texture;
    windowData->width = width;
    windowData->height = height;
    // SDL_Event event;

    return 0;
}

void DestroyWindow(WindowData *windowData)
{
    SDL_DestroyTexture(windowData->texture);
    SDL_DestroyRenderer(windowData->renderer);
    SDL_DestroyWindow(windowData->window);
    SDL_Quit();
    
}

void PresentWindow(WindowData *windowData)
{
    // Upload CPU buffer → GPU texture

    SDL_UpdateTexture(
        windowData->texture,
        NULL,
        windowData->frameBuffer,
        windowData->width * 3);

    SDL_RenderClear(windowData->renderer);
    SDL_RenderCopy(windowData->renderer, windowData->texture, NULL, NULL);
    SDL_RenderPresent(windowData->renderer);
}