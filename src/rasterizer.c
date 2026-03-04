#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "rasterizer.h"
#include "vector.h"

float edge_function(Vertex v0, Vertex v1, float px, float py);
float LinearInterpolate(float x0, float y0, float x1, float y1, int x);
Vertex ConvertVertexToScreenSpace(Vertex nv, FrameBuffer *fb);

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
    Vertex v0Screen = ConvertVertexToScreenSpace(v0, fb);
    Vertex v1Screen = ConvertVertexToScreenSpace(v1, fb);
    Vertex v2Screen = ConvertVertexToScreenSpace(v2, fb);

    // Compute bounding box
    int minX = (int)fminf(fminf(v0Screen.x, v1Screen.x), v2Screen.x);
    int maxX = (int)fmaxf(fmaxf(v0Screen.x, v1Screen.x), v2Screen.x);
    int minY = (int)fminf(fminf(v0Screen.y, v1Screen.y), v2Screen.y);
    int maxY = (int)fmaxf(fmaxf(v0Screen.y, v1Screen.y), v2Screen.y);

    Vector2 v01, v12, v20;

    //need to make sure the points are down in a clockwise fashion
    v01 = Vector2FromPoints(v0Screen.x, v0Screen.y, v1Screen.x, v1Screen.y);
    v12 = Vector2FromPoints(v1Screen.x, v1Screen.y, v2Screen.x, v2Screen.y);
    v20 = Vector2FromPoints(v2Screen.x, v2Screen.y, v0Screen.x, v0Screen.y);

    Vector2 v0P,v1P,v2P;
    float v01PDot,v12PDot,v20PDot;

    for (int x = minX; x < maxX; x++)
    {
        for (int y = minY; y < maxY; y++)
        {
            v0P = Vector2FromPoints(v0Screen.x, v0Screen.y, x, y);
            v01PDot = Vector2DotProduct(Vector2Perpendicular(v01), v0P);

            v1P = Vector2FromPoints(v1Screen.x, v1Screen.y, x, y);
            v12PDot = Vector2DotProduct(Vector2Perpendicular(v12), v1P);

            v2P = Vector2FromPoints(v2Screen.x, v2Screen.y, x, y);
            v20PDot = Vector2DotProduct(Vector2Perpendicular(v20), v2P);


            if (v01PDot > 0 && v12PDot > 0 && v20PDot > 0)
                SetPixel(fb, x, y, v0.r, v0.g, (float)(maxY-y+x)/(maxY-minY+x));
                
            
        }
    }
}

void RasterizeLine(FrameBuffer *fb, Vertex v1, Vertex v2)
{
    Vertex v1Screen = ConvertVertexToScreenSpace(v1, fb);
    Vertex v2Screen = ConvertVertexToScreenSpace(v2, fb);
    int minX = (int)fminf(v1Screen.x, v2Screen.x);
    int maxX = (int)fmaxf(v1Screen.x, v2Screen.x);

    for (int i = minX; i < maxX; i++)
    {
        int y = (int)LinearInterpolate(v1Screen.x, v1Screen.y, v2Screen.x, v2Screen.y, i);
        SetPixel(fb, i, y, v1.r, v1.g, v1.b);
    }
}

Vertex ConvertVertexToScreenSpace(Vertex nv, FrameBuffer *fb)
{
    Vertex screenSpace;
    screenSpace.x = (nv.x + 1.0f) * fb->width / 2.0f;
    screenSpace.y = (nv.y + 1.0f) * fb->height / 2.0f;
    screenSpace.r = nv.r;
    screenSpace.g = nv.g;
    screenSpace.b = nv.b;
    return screenSpace;
}

float LinearInterpolate(float x0, float y0, float x1, float y1, int x)
{
    float y = (y0 * (x1 - x) + y1 * (x - x0)) / (x1 - x0);
    return y;
}
