#ifndef DECORATIONOBJECT_H
#define DECORATIONOBJECT_H

#include "Vector2D.h"

class DecorationObject {
private:
    Vector2D position;
    float speed;
    int radius;
    int color;

public:
    DecorationObject();
    DecorationObject(const Vector2D& pos, float spd, int rad, int col);

    void update(int windowHeight);
    void draw() const;

    void reset(float x, float y, float spd, int rad, int col);
};

#endif
