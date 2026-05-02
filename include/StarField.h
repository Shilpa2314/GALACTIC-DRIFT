#ifndef STARFIELD_H
#define STARFIELD_H

#include <graphics.h>
#include <vector>

class StarField {
private:
    struct Star {
        float x, y;
        float speed;
        int color;
    };

    int width;
    int height;
    std::vector<Star> stars;

public:
    StarField(int w, int h, int count);

    void update();
    void draw() const;
};

#endif
