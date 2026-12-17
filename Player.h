#pragma once

class Player {
public:
    Player(float startX, float startY);

    void moveLeft(float dt);
    void moveRight(float dt, float boardWidth);
    void loseLife();

    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    int getLives() const;
    bool isAlive() const;

private:
    float m_x;
    float m_y;
    float m_width;
    float m_height;
    float m_speed;
    int m_lives;
};