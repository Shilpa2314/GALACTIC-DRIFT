#include "Player.h"
#include "ShapePlayer.h"

Player::Player()
    : position(0, 0),
      width(50),
      height(65),
      speed(10.0f),
      lives(3),
      hitFlash(false),
      hitFlashFrames(0) {}

Player::Player(const Vector2D& startPos, int w, int h, float spd)
    : position(startPos),
      width(w),
      height(h),
      speed(spd),
      lives(3),
      hitFlash(false),
      hitFlashFrames(0) {}

void Player::update(int windowWidth, int windowHeight) {
    float halfW = width / 2.0f;
    float halfH = height / 2.0f;

    if (position.x < halfW) position.x = halfW;
    if (position.x > windowWidth - halfW) position.x = windowWidth - halfW;
    if (position.y < halfH) position.y = halfH;
    if (position.y > windowHeight - halfH) position.y = windowHeight - halfH;

    updateHitFeedback();
}

void Player::draw() const {
    drawPlayerShape(position.x, position.y, lives, hitFlash);
}

const Vector2D& Player::getPosition() const { return position; }
int Player::getWidth() const { return width; }
int Player::getHeight() const { return height; }

void Player::moveLeft()  { position.x -= speed; }
void Player::moveRight() { position.x += speed; }
void Player::moveUp()    { position.y -= speed; }
void Player::moveDown()  { position.y += speed; }

void Player::takeDamage() {
    if (lives > 0) lives--;
    hitFlash = true;
    hitFlashFrames = 12; // 12 frames of flash
}

int Player::getLives() const { return lives; }

void Player::reset(const Vector2D& pos) {
    position = pos;
    lives = 3;
    hitFlash = false;
    hitFlashFrames = 0;
}

void Player::updateHitFeedback() {
    if (hitFlashFrames > 0) {
        hitFlashFrames--;
        if (hitFlashFrames == 0) {
            hitFlash = false;
        }
    }
}

bool Player::isHitFlashing() const {
    return hitFlash;
}
