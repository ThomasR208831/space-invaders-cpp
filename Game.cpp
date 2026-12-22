#include "Game.h"
#include <cstdlib>
#include <ctime>

Game::Game()
    : m_player(370.f, 530.f),
      m_shootCooldown(0.f),
      m_enemyShootTimer(1.2f),
      m_enemyDirection(1.f),
      m_enemySpeed(80.f),
      m_score(0),
      m_gameOver(false),
      m_victory(false)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    spawnEnemies();
}

void Game::reset() {
    m_player = Player(370.f, 530.f);
    m_bullets.clear();
    m_enemies.clear();
    m_shootCooldown = 0.f;
    m_enemyShootTimer = 1.2f;
    m_enemyDirection = 1.f;
    m_enemySpeed = 80.f;
    m_score = 0;
    m_gameOver = false;
    m_victory = false;
    spawnEnemies();
}

void Game::spawnEnemies() {
    const int rows = 4;
    const int cols = 8;
    const float startX = 150.f;
    const float startY = 50.f;
    const float stepX = 65.f;
    const float stepY = 40.f;

    for (int r = 0; r < rows; ++r) {
        int hp = (r == 0) ? 2 : 1;
        int points = (r == 0) ? 20 : 10;

        for (int c = 0; c < cols; ++c) {
            float x = startX + c * stepX;
            float y = startY + r * stepY;
            m_enemies.emplace_back(x, y, hp, points);
        }
    }
}

void Game::movePlayerLeft(float dt) {
    if (m_gameOver || m_victory) return;
    m_player.moveLeft(dt);
}

void Game::movePlayerRight(float dt) {
    if (m_gameOver || m_victory) return;
    m_player.moveRight(dt, BOARD_WIDTH);
}

void Game::playerShoot() {
    if (m_gameOver || m_victory) return;

    if (m_shootCooldown <= 0.f) {
        float bulletX = m_player.getX() + m_player.getWidth() / 2.f - 3.f;
        float bulletY = m_player.getY() - 16.f;
        m_bullets.emplace_back(bulletX, bulletY, -500.f); 
        m_shootCooldown = 0.25f;
    }
}

void Game::enemyShoot() {
    if (m_gameOver || m_victory || m_enemies.empty()) return;

    size_t index = static_cast<size_t>(std::rand()) % m_enemies.size();
    const Enemy& shooter = m_enemies[index];

    float bulletX = shooter.getX() + shooter.getWidth() / 2.f - 3.f;
    float bulletY = shooter.getY() + shooter.getHeight();
    m_bullets.emplace_back(bulletX, bulletY, 300.f); 
}

void Game::update(float dt) {
    if (m_gameOver || m_victory) return;

    if (m_shootCooldown > 0.f) {
        m_shootCooldown -= dt;
    }

    m_enemyShootTimer -= dt;
    if (m_enemyShootTimer <= 0.f) {
        enemyShoot();
        m_enemyShootTimer = 1.2f;
    }

    updateBullets(dt);
    updateEnemies(dt);
    handleCollisions();
    removeInactiveObjects();

    if (m_enemies.empty()) {
        m_victory = true;
    }
}

void Game::updateBullets(float dt) {
    for (auto& bullet : m_bullets) {
        bullet.update(dt);
        if (bullet.isOffScreen(BOARD_HEIGHT)) {
            bullet.destroy();
        }
    }
}

void Game::updateEnemies(float dt) {
    float dx = m_enemyDirection * m_enemySpeed * dt;
    bool hitEdge = false;

    for (auto& enemy : m_enemies) {
        enemy.move(dx, 0.f);

        if (m_enemyDirection > 0.f && enemy.getX() + enemy.getWidth() >= BOARD_WIDTH) {
            hitEdge = true;
        }
        if (m_enemyDirection < 0.f && enemy.getX() <= 0.f) {
            hitEdge = true;
        }
    }

    if (hitEdge) {
        m_enemyDirection = -m_enemyDirection;
        for (auto& enemy : m_enemies) {
            enemy.move(0.f, 20.f);
            if (enemy.getY() + enemy.getHeight() >= m_player.getY()) {
                m_gameOver = true;
            }
        }
    }
}

void Game::handleCollisions() {
    for (auto& bullet : m_bullets) {
        if (!bullet.isActive()) continue;

        if (bullet.isPlayerBullet()) {
            for (auto& enemy : m_enemies) {
                if (!enemy.isAlive()) continue;

                if (checkCollision(
                    bullet.getX(), bullet.getY(), bullet.getWidth(), bullet.getHeight(),
                    enemy.getX(), enemy.getY(), enemy.getWidth(), enemy.getHeight()))
                {
                    bullet.destroy();
                    enemy.takeHit();
                    if (!enemy.isAlive()) {
                        m_score += enemy.getPoints();
                    }
                    break;
                }
            }
        } else {
            if (checkCollision(
                bullet.getX(), bullet.getY(), bullet.getWidth(), bullet.getHeight(),
                m_player.getX(), m_player.getY(), m_player.getWidth(), m_player.getHeight()))
            {
                bullet.destroy();
                m_player.loseLife();
                if (!m_player.isAlive()) {
                    m_gameOver = true;
                }
            }
        }
    }
}

void Game::removeInactiveObjects() {
    for (auto it = m_bullets.begin(); it != m_bullets.end(); ) {
        if (!it->isActive()) {
            it = m_bullets.erase(it);
        } else {
            ++it;
        }
    }

    for (auto it = m_enemies.begin(); it != m_enemies.end(); ) {
        if (!it->isAlive()) {
            it = m_enemies.erase(it);
        } else {
            ++it;
        }
    }
}

bool Game::checkCollision(
    float x1, float y1, float w1, float h1,
    float x2, float y2, float w2, float h2)
{
    return x1 < x2 + w2 &&
           x1 + w1 > x2 &&
           y1 < y2 + h2 &&
           y1 + h1 > y2;
}

const Player& Game::getPlayer() const { return m_player; }
const std::vector<Bullet>& Game::getBullets() const { return m_bullets; }
const std::vector<Enemy>& Game::getEnemies() const { return m_enemies; }
int Game::getScore() const { return m_score; }
bool Game::isGameOver() const { return m_gameOver; }
bool Game::isVictory() const { return m_victory; }