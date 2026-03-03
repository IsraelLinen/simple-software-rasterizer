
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

FrameBuffer createFrameBuffer(int width, int height);
void RasterizeTriangle(FrameBuffer* fb, Vertex v0, Vertex v1, Vertex v2);
