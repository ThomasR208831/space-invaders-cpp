#include <cassert>
#include <iostream>
#include "../Player.h"
#include "../Bullet.h"
#include "../Enemy.h"
#include "../Game.h"

void testPlayer() {
    Player p(100.f, 500.f);
    assert(p.getLives() == 3);
    assert(p.isAlive());

    p.moveLeft(0.1f);
    assert(p.getX() < 100.f);
    p.moveLeft(10.f);
    assert(p.getX() == 0.f);

    p.moveRight(10.f, 800.f);
    assert(p.getX() + p.getWidth() == 800.f);

    p.loseLife();
    assert(p.getLives() == 2);
    p.loseLife();
    p.loseLife();
    assert(p.getLives() == 0);
    assert(!p.isAlive());
    p.loseLife();
    assert(p.getLives() == 0);

    std::cout << "[OK] testPlayer\n";
}

void testBullet() {
    Bullet playerBullet(400.f, 500.f, -500.f);
    assert(playerBullet.isActive());
    assert(playerBullet.isPlayerBullet());

    playerBullet.update(0.1f);
    assert(playerBullet.getY() < 500.f);
    assert(!playerBullet.isOffScreen(600.f));

    playerBullet.update(2.0f);
    assert(playerBullet.isOffScreen(600.f));

    playerBullet.destroy();
    assert(!playerBullet.isActive());

    Bullet enemyBullet(400.f, 100.f, 300.f);
    assert(!enemyBullet.isPlayerBullet());
    enemyBullet.update(2.0f);
    assert(enemyBullet.isOffScreen(600.f));

    std::cout << "[OK] testBullet\n";
}

void testEnemy() {
    Enemy e(200.f, 50.f, 2, 20);
    assert(e.getHp() == 2);
    assert(e.getPoints() == 20);
    assert(e.isAlive());

    e.move(10.f, 5.f);
    assert(e.getX() == 210.f);
    assert(e.getY() == 55.f);

    e.takeHit();
    assert(e.getHp() == 1);
    assert(e.isAlive());

    e.takeHit();
    assert(e.getHp() == 0);
    assert(!e.isAlive());

    e.takeHit();
    assert(e.getHp() == 0);

    std::cout << "[OK] testEnemy\n";
}

void testGame() {
    Game game;
    assert(game.getEnemies().size() == 32);
    assert(game.getBullets().empty());
    assert(game.getScore() == 0);
    assert(!game.isGameOver() && !game.isVictory());

    game.playerShoot();
    assert(game.getBullets().size() == 1);
    assert(game.getBullets()[0].isPlayerBullet());
    game.playerShoot();
    assert(game.getBullets().size() == 1);

    for (int i = 0; i < 80; ++i) {
        game.update(0.01f);
    }
    assert(game.getEnemies().size() == 31);
    assert(game.getScore() == 10);

    game.enemyShoot();
    assert(game.getBullets().size() == 1);
    assert(!game.getBullets()[0].isPlayerBullet());

    game.reset();
    assert(game.getEnemies().size() == 32);
    assert(game.getBullets().empty());
    assert(game.getScore() == 0);

    std::cout << "[OK] testGame\n";
}

int main() {
    testPlayer();
    testBullet();
    testEnemy();
    testGame();

    std::cout << "\nWszystkie testy przeszly pomyslnie!\n";
    return 0;
}