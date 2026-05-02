#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>

const int ENEMY_FIRE_RATE = 25;
const float ENEMY_BULLET_SPEED = 7.5f;

Game::Game(int w, int h)
    : width(w),
      height(h),
      player(Vector2D(w / 2.0f, h - 80.0f), 50, 65, 10.0f),
      frameCount(0),
      enemySpawnIntervalFrames(60),
      fireCooldownFrames(10),
      fireCooldownCounter(0),
      enemyFireCounter(0),
      score(0),
      highScore(0),
      state(State::MENU),
      exitGame(false),
      dyingFrames(0),
      activePage(0),
      shakeFrames(0),
      shakeIntensity(0),
      randomEvents()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    difficulty.updateDifficulty(score);

    starfield = new StarField(width, height, 300);
    decorationField = new DecorationField(width, height, 4);

    enemyFireCounter = ENEMY_FIRE_RATE;
}

Game::~Game()
{
    delete starfield;
    delete decorationField;
}

// ---------------------------------------------------
// HANDLE INPUT (per-frame)
// ---------------------------------------------------
void Game::handleInput()
{
    // Global ESC = exit
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
    {
        exitGame = true;
        state = State::EXITING;
        return;
    }

    // -------- MENU STATE --------
    if (state == State::MENU)
    {
        if (GetAsyncKeyState(VK_RETURN) & 0x8000)
        {
            resetGame();
            state = State::PLAYING;
        }
        return;
    }

    // -------- GAMEOVER STATE --------
    if (state == State::GAMEOVER)
    {
        if (GetAsyncKeyState('R') & 0x8000 || GetAsyncKeyState(VK_RETURN) & 0x8000)
        {
            resetGame();
            state = State::PLAYING;
        }
        return;
    }

    // -------- PAUSED STATE --------
    if (state == State::PAUSED)
    {
        if (GetAsyncKeyState('P') & 0x8000)
        {
            state = State::PLAYING;
        }
        return;
    }

    // -------- DYING STATE (explosion) --------
    if (state == State::DYING)
        return;

    // -------- PLAYING STATE --------
    if (state == State::PLAYING)
    {
        // Pause toggle
        if (GetAsyncKeyState('P') & 0x8000)
        {
            state = State::PAUSED;
            return;
        }

        // Movement
        if (GetAsyncKeyState(VK_LEFT) & 0x8000 || GetAsyncKeyState('A') & 0x8000)
        {
            player.moveLeft();
        }
        if (GetAsyncKeyState(VK_RIGHT) & 0x8000 || GetAsyncKeyState('D') & 0x8000)
        {
            player.moveRight();
        }
        if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000)
        {
            player.moveUp();
        }
        if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000)
        {
            player.moveDown();
        }

        // Firing
        if (fireCooldownCounter > 0)
            fireCooldownCounter--;

        if ((GetAsyncKeyState(VK_SPACE) & 0x8000) && fireCooldownCounter == 0)
        {
            Vector2D pos = player.getPosition();
            bullets.emplace_back(
                Vector2D(pos.x, pos.y - player.getHeight() / 2.0f),
                12.0f);
            fireCooldownCounter = fireCooldownFrames;
        }
    }
}

// ---------------------------------------------------
// UPDATE GAME LOGIC
// ---------------------------------------------------
void Game::update()
{
    if (state == State::EXITING)
        return;

    frameCount++;

    // Background always updates
    starfield->update();
    decorationField->update();
    randomEvents.update(width, height); // All comets + rare events

    // -------- MENU / PAUSED / GAMEOVER simple states --------
    if (state == State::MENU)
    {
        return;
    }

    if (state == State::PAUSED)
    {
        return;
    }

    if (state == State::DYING)
    {
        // Only explosion animation continues during dying
        for (auto &ex : explosions)
        {
            ex.update();
        }
        explosions.erase(
            std::remove_if(explosions.begin(), explosions.end(),
                           [](const Explosion &ex)
                           { return ex.isFinished(); }),
            explosions.end());

        dyingFrames--;
        if (dyingFrames <= 0)
        {
            state = State::GAMEOVER;
        }
        return;
    }

    if (state == State::GAMEOVER)
    {
        return;
    }

    // -------- PLAYING STATE --------
    player.update(width, height);

    for (auto &b : bullets)
    {
        b.update();
    }

    for (auto &eb : enemyBullets)
    {
        eb.update(height);
    }

    // Spawn enemies
    if (frameCount % enemySpawnIntervalFrames == 0)
    {
        spawnEnemy();
    }

    // Enemy fire
    if (enemyFireCounter > 0)
    {
        enemyFireCounter--;
    }
    else
    {
        spawnEnemyBullet();
        enemyFireCounter = ENEMY_FIRE_RATE + (rand() % 10 - 5);
        if (enemyFireCounter < 10)
            enemyFireCounter = 10;
    }

    // Enemies update (tracking + dodge)
    float playerX = player.getPosition().x;
    for (auto &e : enemies)
    {
        e.update(width, height, playerX, difficulty, bullets);
    }

    // Enemy vs enemy soft collision (bounce apart)
    resolveEnemyCollisions();

    // Collision handling
    checkCollisions();

    // Enemies that bypass bottom (damage player)
    for (auto &e : enemies)
    {
        if (!e.isActive())
        {
            const Vector2D &pos = e.getPosition();
            if (pos.y - e.getHeight() / 2 > height)
            {
                player.takeDamage();
                if (player.getLives() <= 0 &&
                    state != State::DYING &&
                    state != State::GAMEOVER)
                {
                    startPlayerDeath();
                }
            }
        }
    }

    // Explosions
    for (auto &ex : explosions)
    {
        ex.update();
    }
    explosions.erase(
        std::remove_if(explosions.begin(), explosions.end(),
                       [](const Explosion &ex)
                       { return ex.isFinished(); }),
        explosions.end());

    // Engine exhaust trails
    updateExhaust();

    // Cleanup inactive bullets/enemies
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
                       [](const Bullet &b)
                       { return !b.isActive(); }),
        bullets.end());

    enemyBullets.erase(
        std::remove_if(enemyBullets.begin(), enemyBullets.end(),
                       [](const EnemyBullet &eb)
                       { return !eb.isActive(); }),
        enemyBullets.end());

    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
                       [](const Enemy &e)
                       { return !e.isActive(); }),
        enemies.end());
}

// ---------------------------------------------------
// RENDER FRAME (Double-buffered)
// ---------------------------------------------------
void Game::render()
{
    setactivepage(activePage);
    setvisualpage(1 - activePage);
    cleardevice();

    // Screen shake
    int shakeX = 0, shakeY = 0;
    if (shakeFrames > 0)
    {
        shakeX = (rand() % (shakeIntensity * 2 + 1)) - shakeIntensity;
        shakeY = (rand() % (shakeIntensity * 2 + 1)) - shakeIntensity;
        shakeFrames--;
    }
    setviewport(shakeX, shakeY, width + shakeX, height + shakeY, 0);

    // Background
    starfield->draw();
    decorationField->draw();
    randomEvents.draw();

    // Exhaust trails (hidden in GAMEOVER)
    drawExhaust();

    if (state == State::MENU)
    {
        // Show menu only
        drawMenu();
    }
    else
    {
        // Player / enemies / bullets depending on state
        if (state == State::PLAYING || state == State::DYING)
        {
            // Player (not drawn during death explosion)
            if (state != State::DYING)
            {
                player.draw();
            }

            // Only show bullets during active gameplay
            if (state == State::PLAYING)
            {
                for (const auto &b : bullets)
                    b.draw();
                for (const auto &eb : enemyBullets)
                    eb.draw();
            }

            // Enemies visible until GAMEOVER
            if (state != State::GAMEOVER)
            {
                for (const auto &e : enemies)
                    e.draw();
            }
        }

        // Explosions always drawn
        for (const auto &ex : explosions)
        {
            ex.draw();
        }

        // HUD + overlays
        if (state == State::PLAYING)
        {
            drawHUD();
        }
        else if (state == State::PAUSED)
        {
            drawHUD();
            drawPause();
        }
        else if (state == State::DYING)
        {
            drawHUD();
        }
        else if (state == State::GAMEOVER)
        {
            drawGameOver();
        }
    }

    // Reset viewport
    setviewport(0, 0, width, height, 0);

    activePage = 1 - activePage;
}

// ---------------------------------------------------
// SPAWN ENEMY
// ---------------------------------------------------
void Game::spawnEnemy()
{
    if ((int)enemies.size() >= MAX_ENEMIES)
        return;

    int enemyWidth = 60;
    int enemyHeight = 50;

    int leftBound = 100;
    int rightBound = width - 100;

    float x = (float)(leftBound + rand() % (rightBound - leftBound));
    float y = (float)(enemyHeight / 2);

    float vertSpeed = difficulty.enemyVerticalSpeed;
    float horizSpeed = 0.0f;

    int colors[] = {RED, MAGENTA, LIGHTRED, LIGHTGREEN, LIGHTMAGENTA};
    int col = colors[rand() % 5];

    enemies.emplace_back(
        Vector2D(x, y),
        enemyWidth,
        enemyHeight,
        vertSpeed,
        horizSpeed,
        col);
}

// ---------------------------------------------------
// SPAWN ENEMY BULLET
// ---------------------------------------------------
void Game::spawnEnemyBullet()
{
    if (enemies.empty())
        return;

    // Pick a random active enemy
    for (int attempt = 0; attempt < 5; ++attempt)
    {
        int idx = rand() % enemies.size();
        if (enemies[idx].isActive())
        {
            Vector2D pos = enemies[idx].getPosition();
            enemyBullets.emplace_back(
                Vector2D(pos.x, pos.y + enemies[idx].getHeight() / 2.0f),
                ENEMY_BULLET_SPEED);
            break;
        }
    }
}

// ---------------------------------------------------
// EXHAUST (Player + Enemies)
// ---------------------------------------------------
void Game::updateExhaust()
{
    // Player exhaust
    {
        Particle p;
        p.x = player.getPosition().x;
        p.y = player.getPosition().y + player.getHeight() / 2.0f;
        p.vx = (rand() % 3 - 1) * 0.3f;
        p.vy = 0.8f;
        p.life = 6; // short, tight
        p.color = YELLOW;
        p.isDebris = false;
        exhaustParticles.push_back(p);
    }

    // Enemy exhaust
    for (const auto &e : enemies)
    {
        if (!e.isActive())
            continue;
        Particle p;
        p.x = e.getPosition().x;
        p.y = e.getPosition().y + e.getHeight() / 2.0f;
        p.vx = (rand() % 3 - 1) * 0.2f;
        p.vy = 1.2f;
        p.life = 14; // longer, aggressive tails
        p.color = LIGHTRED;
        p.isDebris = false;
        exhaustParticles.push_back(p);
    }

    // Move and trim
    for (auto &p : exhaustParticles)
    {
        p.x += p.vx;
        p.y += p.vy;
        p.life--;
    }

    exhaustParticles.erase(
        std::remove_if(exhaustParticles.begin(), exhaustParticles.end(),
                       [](const Particle &p)
                       { return p.life <= 0; }),
        exhaustParticles.end());
}

void Game::drawExhaust() const
{
    if (state == State::GAMEOVER)
        return;
    for (const auto &p : exhaustParticles)
    {
        putpixel((int)p.x, (int)p.y, p.color);
    }
}

// ---------------------------------------------------
// ENEMY-ENEMY COLLISION RESOLUTION (soft bounce)
// ---------------------------------------------------
void Game::resolveEnemyCollisions()
{
    for (size_t i = 0; i < enemies.size(); ++i)
    {
        if (!enemies[i].isActive())
            continue;
        for (size_t j = i + 1; j < enemies.size(); ++j)
        {
            if (!enemies[j].isActive())
                continue;

            float xi = enemies[i].getPosition().x;
            float xj = enemies[j].getPosition().x;
            float halfWi = enemies[i].getWidth() / 2.0f;
            float halfWj = enemies[j].getWidth() / 2.0f;

            float minDist = halfWi + halfWj;
            float dx = xj - xi;

            if (std::fabs(dx) < minDist)
            {
                float overlap = minDist - std::fabs(dx);
                float push = overlap / 2.0f;

                if (dx > 0)
                {
                    enemies[i].moveX(-push);
                    enemies[j].moveX(+push);
                }
                else
                {
                    enemies[i].moveX(+push);
                    enemies[j].moveX(-push);
                }
            }
        }
    }
}

// ---------------------------------------------------
// COLLISION CHECKS
// ---------------------------------------------------
void Game::checkCollisions()
{
    // Player bullets vs enemies
    for (auto &b : bullets)
    {
        if (!b.isActive())
            continue;
        for (auto &e : enemies)
        {
            if (!e.isActive())
                continue;
            if (checkBulletEnemyCollision(b, e))
            {
                const Vector2D &ePos = e.getPosition();
                explosions.emplace_back(ePos.x, ePos.y);
                explosions.back().triggerEnemyExplosion();

                b.deactivate();
                e.deactivate();

                score += 10;
                if (score > highScore)
                    highScore = score;
                difficulty.updateDifficulty(score);
                break;
            }
        }
    }

    checkPlayerEnemyCollision();
    checkPlayerEnemyBulletCollision();
}

void Game::checkPlayerEnemyCollision()
{
    if (state != State::PLAYING)
        return;

    const Vector2D &pPos = player.getPosition();
    int pHalfW = player.getWidth() / 2;
    int pHalfH = player.getHeight() / 2;

    int pLeft = (int)(pPos.x - pHalfW);
    int pRight = (int)(pPos.x + pHalfW);
    int pTop = (int)(pPos.y - pHalfH);
    int pBottom = (int)(pPos.y + pHalfH);

    for (auto &e : enemies)
    {
        if (!e.isActive())
            continue;
        const Vector2D &ePos = e.getPosition();
        int eHalfW = e.getWidth() / 2;
        int eHalfH = e.getHeight() / 2;

        int eLeft = (int)(ePos.x - eHalfW);
        int eRight = (int)(ePos.x + eHalfW);
        int eTop = (int)(ePos.y - eHalfH);
        int eBottom = (int)(ePos.y + eHalfH);

        bool overlap = !(pRight < eLeft || pLeft > eRight ||
                         pBottom < eTop || pTop > eBottom);
        if (overlap)
        {
            // Enemy explosion
            explosions.emplace_back(ePos.x, ePos.y);
            explosions.back().triggerEnemyExplosion();

            e.deactivate();

            // Player collision explosion + death
            startPlayerDeath();
            return;
        }
    }
}

void Game::checkPlayerEnemyBulletCollision()
{
    if (state != State::PLAYING)
        return;

    const Vector2D &pPos = player.getPosition();
    int pHalfW = player.getWidth() / 2;
    int pHalfH = player.getHeight() / 2;

    int pLeft = (int)(pPos.x - pHalfW);
    int pRight = (int)(pPos.x + pHalfW);
    int pTop = (int)(pPos.y - pHalfH);
    int pBottom = (int)(pPos.y + pHalfH);

    for (auto &eb : enemyBullets)
    {
        if (!eb.isActive())
            continue;
        const Vector2D &bPos = eb.getPosition();
        int bx = (int)bPos.x;
        int by = (int)bPos.y;

        if (bx >= pLeft && bx <= pRight &&
            by >= pTop && by <= pBottom)
        {
            eb.deactivate();
            player.takeDamage();

            if (player.getLives() <= 0)
            {
                startPlayerDeath();
            }
            return;
        }
    }
}

bool Game::checkBulletEnemyCollision(const Bullet &b, const Enemy &e) const
{
    const Vector2D &bPos = b.getPosition();
    const Vector2D &ePos = e.getPosition();

    int eHalfW = e.getWidth() / 2;
    int eHalfH = e.getHeight() / 2;

    int left = (int)(ePos.x - eHalfW);
    int right = (int)(ePos.x + eHalfW);
    int top = (int)(ePos.y - eHalfH);
    int bottom = (int)(ePos.y + eHalfH);

    int bx = (int)bPos.x;
    int by = (int)bPos.y;

    bool hit = (bx >= left && bx <= right &&
                by >= top && by <= bottom);

    if (hit)
    {
        // Trigger shake when enemy killed
        ((Game *)this)->shakeFrames = 8;
        ((Game *)this)->shakeIntensity = 3;
    }

    return hit;
}

// ---------------------------------------------------
// HUD / UI
// ---------------------------------------------------
void Game::drawHUD() const
{
    setcolor(WHITE);

    std::string scoreText = "Score: " + std::to_string(score);
    outtextxy(10, 10, const_cast<char *>(scoreText.c_str()));

    std::string hiText = "High: " + std::to_string(highScore);
    outtextxy(10, 25, const_cast<char *>(hiText.c_str()));

    // Lives as hearts (triangles)
    outtextxy(10, height - 50, const_cast<char *>("Lives:"));
    int lives = player.getLives();
    for (int i = 0; i < lives; ++i)
    {
        int baseX = 60 + i * 20;
        int baseY = height - 45;
        setcolor(LIGHTRED);
        line(baseX, baseY, baseX - 5, baseY + 7);
        line(baseX, baseY, baseX + 5, baseY + 7);
        line(baseX - 5, baseY + 7, baseX + 5, baseY + 7);
    }
}

void Game::drawGameOver() const
{
    std::string title = "GAME OVER";
    std::string msg = "Press R or ENTER to restart, ESC to quit";
    std::string scoreText = "Final Score: " + std::to_string(score);
    std::string hiText = "High Score:  " + std::to_string(highScore);

    setcolor(LIGHTRED);
    int tw = textwidth(const_cast<char *>(title.c_str()));
    int th = textheight(const_cast<char *>(title.c_str()));
    int x = width / 2 - tw / 2;
    int y = height / 2 - th * 2;
    outtextxy(x, y, const_cast<char *>(title.c_str()));

    setcolor(WHITE);
    outtextxy(width / 2 - textwidth(const_cast<char *>(scoreText.c_str())) / 2,
              y + th + 10, const_cast<char *>(scoreText.c_str()));
    outtextxy(width / 2 - textwidth(const_cast<char *>(hiText.c_str())) / 2,
              y + th + 25, const_cast<char *>(hiText.c_str()));
    outtextxy(width / 2 - textwidth(const_cast<char *>(msg.c_str())) / 2,
              y + th + 50, const_cast<char *>(msg.c_str()));
}

void Game::drawMenu() const
{
    std::string title = "GALACTIC DRIFT";
    std::string subtitle = "Press ENTER to Start";
    std::string info = "WASD/Arrows: Move   SPACE: Shoot   P: Pause   ESC: Quit";

    setcolor(LIGHTCYAN);

    int tw = textwidth(const_cast<char *>(title.c_str()));
    int th = textheight(const_cast<char *>(title.c_str()));
    int x = width / 2 - tw / 2;
    int y = height / 2 - th * 2;
    outtextxy(x, y, const_cast<char *>(title.c_str()));

    setcolor(WHITE);
    outtextxy(width / 2 - textwidth(const_cast<char *>(subtitle.c_str())) / 2,
              y + th + 20, const_cast<char *>(subtitle.c_str()));

    outtextxy(width / 2 - textwidth(const_cast<char *>(info.c_str())) / 2,
              y + th + 40, const_cast<char *>(info.c_str()));
}

void Game::drawPause() const
{
    std::string msg = "PAUSED - Press P to resume";
    setcolor(YELLOW);
    outtextxy(width / 2 - textwidth(const_cast<char *>(msg.c_str())) / 2,
              height / 2, const_cast<char *>(msg.c_str()));
}

// ---------------------------------------------------
// PLAYER DEATH / RESET / MAIN LOOP
// ---------------------------------------------------
void Game::startPlayerDeath()
{
    if (state == State::DYING || state == State::GAMEOVER)
        return;

    const Vector2D &pPos = player.getPosition();
    explosions.emplace_back(pPos.x, pPos.y);
    explosions.back().triggerPlayerExplosion();

    state = State::DYING;
    dyingFrames = 60; // explosion hold time
    shakeFrames = 12;
    shakeIntensity = 6;
}

void Game::resetGame()
{
    score = 0;
    difficulty.updateDifficulty(score);

    bullets.clear();
    enemyBullets.clear();
    enemies.clear();
    explosions.clear();
    exhaustParticles.clear();

    player.reset(Vector2D(width / 2.0f, height - 80.0f));

    state = State::PLAYING;
    frameCount = 0;
    enemyFireCounter = ENEMY_FIRE_RATE;
}

void Game::run()
{
    const int targetFrameMs = 16; // ~60 FPS

    while (!exitGame)
    {
        clock_t start = clock();

        handleInput();
        update();
        render();

        clock_t end = clock();
        int elapsedMs = static_cast<int>((end - start) * 1000 / CLOCKS_PER_SEC);
        if (elapsedMs < targetFrameMs)
        {
            delay(targetFrameMs - elapsedMs);
        }
    }
}