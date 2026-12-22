#include "Enemy.h"

Enemy::Enemy(float startX, float startY, int hp, int points)
    : m_x(startX),
      m_y(startY),
      m_width(45.f),
      m_height(25.f),
      m_hp(hp),
      m_points(points)
{
}

void Enemy::move(float dx, float dy) {
    m_x += dx;
    m_y += dy;
}

void Enemy::takeHit() {
    if (m_hp > 0) {
        m_hp--;
    }
}

float Enemy::getX() const { return m_x; }
float Enemy::getY() const { return m_y; }
float Enemy::getWidth() const { return m_width; }
float Enemy::getHeight() const { return m_height; }
int Enemy::getHp() const { return m_hp; }
int Enemy::getPoints() const { return m_points; }
bool Enemy::isAlive() const { return m_hp > 0; }