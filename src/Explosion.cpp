#include "Explosion.h"
#include <cstdlib>
#include <algorithm>

Explosion::Explosion(float centerX, float centerY)
    : cx(centerX), cy(centerY),
      flashStage(0), flashTimer(0),
      shockwaveLife(0) {}

void Explosion::triggerEnemyExplosion() {
    flashStage = 1;
    flashTimer = 3;
    shockwaveLife = 0;

    particles.clear();
    for (int i = 0; i < 16; i++) {
        Particle p;
        p.x = cx;
        p.y = cy;
        p.vx = (rand() % 6 - 3) * 0.6f;
        p.vy = (rand() % 6 - 3) * 0.6f;
        p.life = 15 + rand() % 10;
        p.color = YELLOW;
        p.isDebris = false;
        particles.push_back(p);
    }
}

void Explosion::triggerPlayerExplosion() {
    flashStage = 1;
    flashTimer = 4;
    shockwaveLife = 25;

    particles.clear();

    // Smoke
    for (int i = 0; i < 12; i++) {
        Particle p;
        p.x = cx;
        p.y = cy;
        p.vx = (rand() % 7 - 3) * 0.4f;
        p.vy = (rand() % 7 - 3) * 0.4f;
        p.life = 35 + rand() % 20;
        p.color = DARKGRAY;
        p.isDebris = false;
        particles.push_back(p);
    }

    // Debris
    for (int i = 0; i < 4; i++) {
        Particle p;
        p.x = cx;
        p.y = cy;
        p.vx = (rand() % 7 - 3) * 0.5f;
        p.vy = (rand() % 7 - 3) * 0.5f;
        p.life = 25 + rand() % 10;
        p.color = LIGHTRED;
        p.isDebris = true;
        particles.push_back(p);
    }
}

void Explosion::update() {
    if (flashStage > 0) {
        flashTimer--;
        if (flashTimer <= 0) {
            flashStage++;
            flashTimer = 3;
            if (flashStage > 3) flashStage = 0;
        }
    }

    if (shockwaveLife > 0)
        shockwaveLife--;

    for (auto& p : particles) {
        p.x += p.vx;
        p.y += p.vy;
        p.life--;
    }

    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
                       [](const Particle& p){ return p.life <= 0; }),
        particles.end()
    );
}

void Explosion::draw() const {
    // Flash
    if (flashStage == 1) {
        setcolor(WHITE);
        circle((int)cx, (int)cy, 24);
    } else if (flashStage == 2) {
        setcolor(YELLOW);
        circle((int)cx, (int)cy, 16);
    } else if (flashStage == 3) {
        setcolor(RED);
        circle((int)cx, (int)cy, 8);
    }

    // Shockwave (player)
    if (shockwaveLife > 0) {
        int r1 = 30 + (25 - shockwaveLife);
        int r2 = 45 + (25 - shockwaveLife);

        setcolor(LIGHTGRAY);
        circle((int)cx, (int)cy, r1);
        setcolor(WHITE);
        circle((int)cx, (int)cy, r2);
    }

    // Particles
    for (const auto& p : particles) {
        if (!p.isDebris) {
            putpixel((int)p.x, (int)p.y, p.color);
        } else {
            setcolor(p.color);
            line(p.x, p.y, p.x + 4, p.y + 2);
            line(p.x, p.y, p.x - 3, p.y + 2);
            line(p.x - 3, p.y + 2, p.x + 4, p.y + 2);
        }
    }
}

bool Explosion::isFinished() const {
    return flashStage == 0 && particles.empty() && shockwaveLife == 0;
}
