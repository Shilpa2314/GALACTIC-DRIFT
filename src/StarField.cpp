#include "StarField.h"
#include <cstdlib>

StarField::StarField(int w, int h, int count)
    : width(w), height(h)
{
    stars.reserve(count);
    for (int i = 0; i < count; ++i) {
        Star s;
        s.x = rand() % width;
        s.y = rand() % height;
        int layer = rand() % 3;
        if (layer == 0) { s.speed = 0.8f;  s.color = DARKGRAY; }
        else if (layer == 1) { s.speed = 1.5f; s.color = LIGHTGRAY; }
        else { s.speed = 2.3f; s.color = WHITE; }
        stars.push_back(s);
    }
}

void StarField::update() {
    for (auto& s : stars) {
        s.y += s.speed;
        if (s.y > height) {
            s.y = 0;
            s.x = rand() % width;
        }
    }
}

void StarField::draw() const {
    for (const auto& s : stars) {
        putpixel((int)s.x, (int)s.y, s.color);
    }
}
