#include "Bullet.h"

Bullet::Bullet(const Vector2D& pos, float spd)
    : position(pos), speed(spd), active(true) {}

void Bullet::update() {
    if (!active) return;
    position.y -= speed;
    if (position.y < 0) active = false;
}

void Bullet::draw() const {
    if (!active) return;

    // Small upward triangle
    int x = (int)position.x;
    int y = (int)position.y;

    setcolor(WHITE);
    line(x, y - 6, x - 3, y + 3);
    line(x, y - 6, x + 3, y + 3);
    line(x - 3, y + 3, x + 3, y + 3);
}

bool Bullet::isActive() const { return active; }
void Bullet::deactivate() { active = false; }
const Vector2D& Bullet::getPosition() const { return position; }
