#include "Enemy.h"
#include "ShapeEnemy.h"
#include <cmath>

Enemy::Enemy(const Vector2D& pos, int w, int h, float vs, float hs, int col)
    : position(pos),
      width(w),
      height(h),
      vSpeed(vs),
      hSpeed(hs),
      active(true),
      color(col) {}

void Enemy::update(int windowWidth, int windowHeight, float playerX,
                   const Difficulty& diff,
                   const std::vector<Bullet>& playerBullets)
{
    if (!active) return;

    // Vertical movement
    position.y += vSpeed;

    // Basic horizontal tracking toward player
    float dx = playerX - position.x;
    position.x += dx * diff.enemyTrackingFactor;

    // Simple dodge: if any bullet is close horizontally above, sidestep a bit
    for (const auto& b : playerBullets) {
        if (!b.isActive()) continue;
        const Vector2D& bp = b.getPosition();
        if (bp.y < position.y && std::fabs(bp.y - position.y) < 80.0f &&
            std::fabs(bp.x - position.x) < 40.0f)
        {
            if (bp.x < position.x) position.x += 4.0f;
            else position.x -= 4.0f;
            break;
        }
    }

    // Restrict to inner zone (100 px from sides)
    float halfW = width / 2.0f;
    float leftBound  = 100.0f + halfW;
    float rightBound = windowWidth - 100.0f - halfW;

    if (position.x < leftBound) position.x = leftBound;
    if (position.x > rightBound) position.x = rightBound;

    // Deactivate if off bottom
    if (position.y - height / 2.0f > windowHeight + 50) {
        active = false;
    }
}

void Enemy::draw() const {
    if (!active) return;
    drawEnemyShape(position.x, position.y, 4);
}

const Vector2D& Enemy::getPosition() const { return position; }
int Enemy::getWidth() const { return width; }
int Enemy::getHeight() const { return height; }

bool Enemy::isActive() const { return active; }
void Enemy::deactivate() { active = false; }

void Enemy::moveX(float dx) {
    position.x += dx;
}
