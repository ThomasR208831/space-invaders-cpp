#include "Bullet.h"

Bullet::Bullet(float startX, float startY, float speedY)
    : m_x(startX),
      m_y(startY),
      m_width(6.f),
      m_height(16.f),
      m_speedY(speedY),
      m_active(true)
{
}

void Bullet::update(float dt) {
    m_y += m_speedY * dt;
}

void Bullet::destroy() {
    m_active = false;
}

float Bullet::getX() const { return m_x; }
float Bullet::getY() const { return m_y; }
float Bullet::getWidth() const { return m_width; }
float Bullet::getHeight() const { return m_height; }
bool Bullet::isActive() const { return m_active; }
bool Bullet::isPlayerBullet() const { return m_speedY < 0.f; }

bool Bullet::isOffScreen(float boardHeight) const {
    return (m_y + m_height < 0.f) || (m_y > boardHeight);
}