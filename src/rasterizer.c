#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

float edge_function(Vertex v0, Vertex v1, float px, float py);

typedef struct
{
    float x, y;
    float r, g, b;
} Vertex;

typedef struct
{
    int width;
    int height;

    // this data type has no padding
    unsigned char *data;
} FrameBuffer;

FrameBuffer createFrameBuffer(int width, int height)
{
    FrameBuffer fb;
    fb.width = width;
    fb.height = height;
    fb.data = (unsigned char *)malloc(3 * width * height);
    memset(fb.data, 255, 3 * width * height); // Clear to black
    return fb;
}

void SetPixel(FrameBuffer *fb, int x, int y, float r, float g, float b)
{
    if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
        return;

    int index = 3 * (((*fb).width * y) + x);
    fb->data[index] = (unsigned char)(r * 255);
    fb->data[index + 1] = (unsigned char)(g * 255);
    fb->data[index + 2] = (unsigned char)(b * 255);
}

float edge_function(Vertex v0, Vertex v1, float px, float py)
{
    return (px - v0.x) * (v1.y - v0.y) - (py - v0.y) * (v1.x - v0.x);
}

void RasterizeTriangle(FrameBuffer *fb, Vertex v0, Vertex v1, Vertex v2)
{
    // Compute bounding box
    int min_x = (int)fminf(fminf(v0.x, v1.x), v2.x);
    int max_x = (int)fmaxf(fmaxf(v0.x, v1.x), v2.x);
    int min_y = (int)fminf(fminf(v0.y, v1.y), v2.y);
    int max_y = (int)fmaxf(fmaxf(v0.y, v1.y), v2.y);

    // Iterate through pixels in the bounding box
    for (int y = min_y; y <= max_y; y++)
    {
        for (int x = min_x; x <= max_x; x++)
        {
            // Evaluate edge functions
            float w0 = edge_function(v1, v2, x + 0.5f, y + 0.5f);
            float w1 = edge_function(v2, v0, x + 0.5f, y + 0.5f);
            float w2 = edge_function(v0, v1, x + 0.5f, y + 0.5f);

            // Check if the point is inside the triangle
            if ((w0 >= 0 && w1 >= 0 && w2 >= 0) ||
                (w0 <= 0 && w1 <= 0 && w2 <= 0))
            {
                SetPixel(fb, x, y, v0.r, v0.g, v0.b);
            }
        }
    }
}
