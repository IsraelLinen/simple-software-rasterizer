#include <SDL.h>
#include "rasterizer.h"
#include "window.h"
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

void CreateRandomTriangles(Vertex vertices[], int amount)
{
    for (int i = 0; i < amount * 3 - 3; i++)
    {
        float x = 2 * (float)rand() / RAND_MAX - 1.0f;
        float y = 2 * (float)rand() / RAND_MAX - 1.0f;
        float z = 2 * (float)rand() / RAND_MAX - 1.0f;

        Vertex v = {x, y, z, x, y, z};
        vertices[i] = v;
    }
}

int main(void)
{
    int triangleAmount = 100;
    Vertex *vertices = malloc(sizeof(Vertex) * 3 * triangleAmount);
    CreateRandomTriangles(vertices, triangleAmount);

    Vertex v0 = {0, -0.5f, 0, 1.0f, 0.0, 0.0};   // Red top
    Vertex v1 = {-0.5f, 0.5f, 0, 0.0, 1.0, 0.0}; // Green bottom left
    Vertex v2 = {0.5f, 0.5f, 0, 0.0, 0.0, 1.0};  // Blue bottom right

    FrameBuffer buff = createFrameBuffer(WIDTH, HEIGHT);
    WindowData windowData;
    InitializeWindow(&windowData, WIDTH, HEIGHT);
    windowData.frameBuffer = buff.data;

    _Bool running = 1;
    SDL_Event event;

    while (running)
    {

        while (SDL_PollEvent(&event))
            if (event.type == SDL_QUIT)
                running = 0;

        memset(buff.data, 255, WIDTH * HEIGHT * 3);

        for (int i = 0, j = 0; i < triangleAmount; i++, j += 3)
        {
            RasterizeTriangle(&buff, vertices[j], vertices[j + 1], vertices[j + 2]);
        }

        RasterizeTriangle(&buff, v1, v0, v2);
        RasterizeLine(&buff, v1, v0);
        RasterizeLine(&buff, v0, v2);
        RasterizeLine(&buff, v2, v1);

        PresentWindow(&windowData);
    }

    return 0;
}