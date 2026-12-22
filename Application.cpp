#include "Application.h"
#include <optional>
#include <string>

Application::Application()
    : m_window(
        sf::VideoMode({
            static_cast<unsigned int>(Game::BOARD_WIDTH),
            static_cast<unsigned int>(Game::BOARD_HEIGHT)
        }),
        "Space Invaders"
      )
{
    m_window.setFramerateLimit(60);
}

void Application::run() {
    sf::Clock clock;

    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) {
            dt = 0.05f; 
        }

        processEvents();
        update(dt);
        render();
    }
}

void Application::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void Application::update(float dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        m_game.movePlayerLeft(dt);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        m_game.movePlayerRight(dt);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
        m_game.playerShoot();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R) &&
        (m_game.isGameOver() || m_game.isVictory())) {
        m_game.reset();
    }

    m_game.update(dt);
    updateWindowTitle();
}

void Application::updateWindowTitle() {
    std::string title = "Space Invaders | Wynik: " + std::to_string(m_game.getScore())
                      + " | Zycia: " + std::to_string(m_game.getPlayer().getLives());

    if (m_game.isVictory()) {
        title += " | WYGRANA! Nacisnij R, aby zagrac ponownie";
    } else if (m_game.isGameOver()) {
        title += " | GAME OVER! Nacisnij R, aby zagrac ponownie";
    }

    m_window.setTitle(title);
}

void Application::render() {
    m_window.clear(sf::Color(15, 15, 30));

    // Przeciwnik
    for (const auto& enemy : m_game.getEnemies()) {
        sf::RectangleShape enemyShape({ enemy.getWidth(), enemy.getHeight() });
        enemyShape.setPosition({ enemy.getX(), enemy.getY() });
        enemyShape.setFillColor(enemy.getHp() > 1 ? sf::Color::Red : sf::Color::Green);
        m_window.draw(enemyShape);
    }

    // Gracz
    const Player& player = m_game.getPlayer();
    sf::RectangleShape playerShape({ player.getWidth(), player.getHeight() });
    playerShape.setPosition({ player.getX(), player.getY() });
    playerShape.setFillColor(sf::Color::Cyan);
    m_window.draw(playerShape);

    for (const auto& bullet : m_game.getBullets()) {
        sf::RectangleShape bulletShape({ bullet.getWidth(), bullet.getHeight() });
        bulletShape.setPosition({ bullet.getX(), bullet.getY() });
        bulletShape.setFillColor(bullet.isPlayerBullet() ? sf::Color::Yellow : sf::Color::Magenta);
        m_window.draw(bulletShape);
    }

    m_window.display();
}