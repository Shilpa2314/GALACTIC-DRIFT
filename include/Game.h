#ifndef GAME_H
#define GAME_H

#include "Vector2D.h"
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "EnemyBullet.h"
#include "Explosion.h"
#include "Difficulty.h"
#include "StarField.h"
#include "DecorationField.h"
#include "RandomEvents.h"

#include <vector>

class Game
{
public:
    enum class State {
        MENU,
        PLAYING,
        PAUSED,
        DYING,
        GAMEOVER,
        EXITING
    };

    Game(int width, int height);
    ~Game();

    void run();

private:
    int width, height;
    State state;

    Player player;
    std::vector<Bullet> bullets;
    std::vector<EnemyBullet> enemyBullets;
    std::vector<Enemy> enemies;
    std::vector<Explosion> explosions;

    Difficulty difficulty;

    StarField* starfield;
    DecorationField* decorationField;
    RandomEvents randomEvents;

    int frameCount;
    int enemySpawnIntervalFrames;

    int fireCooldownFrames;
    int fireCooldownCounter;

    int enemyFireCounter;
    const int MAX_ENEMIES = 12;

    int score;
    int highScore;

    bool exitGame;

    int dyingFrames;

    int activePage;

    int shakeFrames;
    int shakeIntensity;

    struct Particle {
        float x, y;
        float vx, vy;
        int life;
        int color;
        bool isDebris;
    };

    std::vector<Particle> exhaustParticles;

    // ---- CORE GAME LOOP ----
    void handleInput();
    void update();
    void render();

    // ---- GAMEPLAY ----
    void spawnEnemy();
    void spawnEnemyBullet();
    void resolveEnemyCollisions();
    void checkCollisions();
    bool checkBulletEnemyCollision(const Bullet& b, const Enemy& e) const;

    void checkPlayerEnemyCollision();
    void checkPlayerEnemyBulletCollision();

    void updateExhaust();
    void drawExhaust() const;

    void startPlayerDeath();
    void resetGame();

    // ---- UI ----
    void drawHUD() const;
    void drawMenu() const;
    void drawPause() const;
    void drawGameOver() const;
};

#endif