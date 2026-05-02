#ifndef BULLET_H
#define BULLET_H

#include <graphics.h>
#include "Vector2D.h"

class Bullet {
private:
    Vector2D position;
    float speed;
    bool active;

public:
    Bullet(const Vector2D& pos, float spd);

    void update();
    void draw() const;

    bool isActive() const;
    void deactivate();
    const Vector2D& getPosition() const;
};

#endif
