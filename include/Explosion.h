#ifndef EXPLOSION_H
#define EXPLOSION_H

#include <graphics.h>
#include <vector>

struct Particle {
    float x, y;
    float vx, vy;
    int life;
    int color;
    bool isDebris;
};

class Explosion {
private:
    std::vector<Particle> particles;
    int flashStage;
    int flashTimer;
    float cx, cy;
    int shockwaveLife;

public:
    Explosion(float centerX, float centerY);

    void triggerEnemyExplosion();
    void triggerPlayerExplosion();

    void update();
    void draw() const;

    bool isFinished() const;
};

#endif
