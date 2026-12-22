#pragma once
#include <vector>
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"

class Game {
public:
    static constexpr float BOARD_WIDTH = 800.f;
    static constexpr float BOARD_HEIGHT = 600.f;

    Game();

    void reset();
    void movePlayerLeft(float dt);
    void movePlayerRight(float dt);
    void playerShoot();
    void enemyShoot();
    void update(float dt);

    const Player& getPlayer() const;
    const std::vector<Bullet>& getBullets() const;
    const std::vector<Enemy>& getEnemies() const;
    int getScore() const;
    bool isGameOver() const;
    bool isVictory() const;

private:
    void spawnEnemies();
    void updateBullets(float dt);
    void updateEnemies(float dt);
    void handleCollisions();
    void removeInactiveObjects();

    static bool checkCollision(
        float x1, float y1, float w1, float h1,
        float x2, float y2, float w2, float h2
    );

    Player m_player;
    std::vector<Bullet> m_bullets;
    std::vector<Enemy> m_enemies;
    float m_shootCooldown;
    float m_enemyShootTimer;
    float m_enemyDirection;
    float m_enemySpeed;
    int m_score;
    bool m_gameOver;
    bool m_victory;
};