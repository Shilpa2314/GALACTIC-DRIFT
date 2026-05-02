#ifndef STAR_H
#define STAR_H

#include "Vector2D.h"

class Star {
private:
    Vector2D position;
    float speed;
    int brightness;

public:
    Star();
    Star(const Vector2D& pos, float spd, int bright);

    void update(int windowHeight);
    void draw() const;

    void reset(float x, float y, float spd, int bright);
};

#endif
