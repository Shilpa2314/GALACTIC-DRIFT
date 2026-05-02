#include "Star.h"
#include <graphics.h>

Star::Star()
    : position(0, 0), speed(1.0f), brightness(15) {} // WHITE = 15

Star::Star(const Vector2D& pos, float spd, int bright)
    : position(pos), speed(spd), brightness(bright) {}

void Star::update(int windowHeight) {
    position.y += speed;

    if (position.y >= windowHeight) {
        position.y = 0;
    }
}

void Star::draw() const {
    putpixel(static_cast<int>(position.x), static_cast<int>(position.y), brightness);
}

void Star::reset(float x, float y, float spd, int bright) {
    position.x = x;
    position.y = y;
    speed = spd;
    brightness = bright;
}
