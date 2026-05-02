#ifndef DIFFICULTY_H
#define DIFFICULTY_H

class Difficulty {
public:
    float enemyVerticalSpeed;
    float enemyTrackingFactor;

    Difficulty();

    void updateDifficulty(int score);
};

#endif
