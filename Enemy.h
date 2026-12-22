#pragma once

class Enemy {
public:
    Enemy(float startX, float startY, int hp, int points);

    void move(float dx, float dy);
    void takeHit();

    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    int getHp() const;
    int getPoints() const;
    bool isAlive() const;

private:
    float m_x;
    float m_y;
    float m_width;
    float m_height;
    int m_hp;
    int m_points;
};