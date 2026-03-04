#ifndef VECTOR_H
#define VECTOR_H

typedef struct {

    float x,y;
}Vector2;

Vector2 Vector2FromPoints(float x1, float y1, float x2, float y2);
float Vector2DotProduct(Vector2 v1, Vector2 v2);
Vector2 Vector2Perpendicular(Vector2 v);

#endif