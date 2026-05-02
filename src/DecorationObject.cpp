#include "DecorationObject.h"
#include <graphics.h>

DecorationObject::DecorationObject()
    : position(0, 0), speed(0.5f), radius(20), color(7) {} // LIGHTGRAY = 7

DecorationObject::DecorationObject(const Vector2D& pos, float spd, int rad, int col)
    : position(pos), speed(spd), radius(rad), color(col) {}

void DecorationObject::update(int windowHeight) {
    position.y += speed;

    if (position.y - radius > windowHeight) {
        position.y = -radius;
    }
}

void DecorationObject::draw() const {
    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    fillellipse(static_cast<int>(position.x), static_cast<int>(position.y), radius, radius);
}

void DecorationObject::reset(float x, float y, float spd, int rad, int col) {
    position.x = x;
    position.y = y;
    speed = spd;
    radius = rad;
    color = col;
}
