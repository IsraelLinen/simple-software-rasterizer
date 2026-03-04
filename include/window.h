#include <SDL.h>

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    unsigned char* frameBuffer;
    int width;
    int height;
} WindowData;

int InitializeWindow(WindowData* windowData, int width, int height);
void DestroyWindow(WindowData* windowData);
void PresentWindow(WindowData* windowData);