#include "Player.h"

Player::Player(float startX, float startY)
    : m_x(startX),
      m_y(startY),
      m_width(60.f),
      m_height(20.f),
      m_speed(350.f),
      m_lives(3)
{
}

void Player::moveLeft(float dt) {
    m_x -= m_speed * dt;
    if (m_x < 0.f) {
        m_x = 0.f;
    }
}

void Player::moveRight(float dt, float boardWidth) {
    m_x += m_speed * dt;
    if (m_x + m_width > boardWidth) {
        m_x = boardWidth - m_width;
    }
}

void Player::loseLife() {
    if (m_lives > 0) {
        m_lives--;
    }
}

float Player::getX() const { return m_x; }
float Player::getY() const { return m_y; }
float Player::getWidth() const { return m_width; }
float Player::getHeight() const { return m_height; }
int Player::getLives() const { return m_lives; }
bool Player::isAlive() const { return m_lives > 0; }