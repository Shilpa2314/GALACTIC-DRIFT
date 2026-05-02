#ifndef ENEMY_H
#define ENEMY_H

#include <graphics.h>
#include <vector>
#include "Vector2D.h"
#include "Difficulty.h"
#include "Bullet.h"

class Enemy {
private:
    Vector2D position;
    int width;
    int height;
    float vSpeed;
    float hSpeed;
    bool active;
    int color;

public:
    Enemy(const Vector2D& pos, int w, int h, float vs, float hs, int col);

    void update(int windowWidth, int windowHeight, float playerX,
                const Difficulty& diff,
                const std::vector<Bullet>& playerBullets);

    void draw() const;

    const Vector2D& getPosition() const;
    int getWidth() const;
    int getHeight() const;

    bool isActive() const;
    void deactivate();

    void moveX(float dx);
};

#endif
