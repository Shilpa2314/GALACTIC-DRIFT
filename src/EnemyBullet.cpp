#include "EnemyBullet.h"

EnemyBullet::EnemyBullet(const Vector2D& pos, float spd)
    : position(pos), speed(spd), active(true) {}

void EnemyBullet::update(int windowHeight) {
    if (!active) return;
    position.y += speed;
    if (position.y > windowHeight) active = false;
}

void EnemyBullet::draw() const {
    if (!active) return;

    int x = (int)position.x;
    int y = (int)position.y;

    setcolor(LIGHTRED);
    line(x, y + 6, x - 3, y - 3);
    line(x, y + 6, x + 3, y - 3);
    line(x - 3, y - 3, x + 3, y - 3);
}

bool EnemyBullet::isActive() const { return active; }
void EnemyBullet::deactivate() { active = false; }
const Vector2D& EnemyBullet::getPosition() const { return position; }
