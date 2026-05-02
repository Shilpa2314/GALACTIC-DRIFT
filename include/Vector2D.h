#ifndef VECTOR2D_H
#define VECTOR2D_H

struct Vector2D {
    float x;
    float y;

    Vector2D() : x(0.0f), y(0.0f) {}
    Vector2D(float xx, float yy) : x(xx), y(yy) {}
};

#endif
