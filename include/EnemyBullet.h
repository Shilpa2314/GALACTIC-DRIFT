#ifndef ENEMYBULLET_H
#define ENEMYBULLET_H

#include <graphics.h>
#include "Vector2D.h"

class EnemyBullet {
private:
    Vector2D position;
    float speed;
    bool active;

public:
    EnemyBullet(const Vector2D& pos, float spd);

    void update(int windowHeight);
    void draw() const;

    bool isActive() const;
    void deactivate();
    const Vector2D& getPosition() const;
};

#endif
