#include "vector.h"

Vector2 Vector2FromPoints(float x1, float y1, float x2, float y2)
{
    Vector2 v;
    v.x = x2-x1;
    v.y = y2-y1;
    return v;
}

float Vector2DotProduct(Vector2 v1, Vector2 v2)
{
    return v1.x*v2.x + v1.y*v2.y;
}

Vector2 Vector2Perpendicular(Vector2 v)
{
    Vector2 nv;
    nv.x = -v.y;
    nv.y = v.x;
    return nv;
}