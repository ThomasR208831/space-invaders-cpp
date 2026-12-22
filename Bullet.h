#pragma once

class Bullet {
public:
    Bullet(float startX, float startY, float speedY);

    void update(float dt);
    void destroy();

    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    bool isActive() const;
    bool isPlayerBullet() const;
    bool isOffScreen(float boardHeight) const;

private:
    float m_x;
    float m_y;
    float m_width;
    float m_height;
    float m_speedY;
    bool m_active;
};