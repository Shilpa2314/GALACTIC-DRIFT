#ifndef PLAYER_H
#define PLAYER_H

#include <graphics.h>
#include "Vector2D.h"

class Player {
private:
    Vector2D position;
    int width;
    int height;
    float speed;

    int lives;
    bool hitFlash;
    int hitFlashFrames; // frames remaining for hit flash

public:
    Player();
    Player(const Vector2D& startPos, int w, int h, float spd);

    void update(int windowWidth, int windowHeight);
    void draw() const;

    const Vector2D& getPosition() const;
    int getWidth() const;
    int getHeight() const;

    void moveLeft();
    void moveRight();
    void moveUp();
    void moveDown();

    void takeDamage();
    int getLives() const;
    void reset(const Vector2D& pos);

    void updateHitFeedback();
    bool isHitFlashing() const;
};

#endif
