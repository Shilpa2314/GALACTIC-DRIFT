#include "Difficulty.h"

Difficulty::Difficulty()
    : enemyVerticalSpeed(2.0f),
      enemyTrackingFactor(0.03f) {}

void Difficulty::updateDifficulty(int score) {
    int level = score / 200;
    if (level > 5) level = 5;

    enemyVerticalSpeed = 2.0f + level * 0.5f;
    enemyTrackingFactor = 0.03f + level * 0.01f;
}
