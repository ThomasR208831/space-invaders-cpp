#include "Application.h"
#include <optional>

Application::Application()
    : m_window(sf::VideoMode({ static_cast<unsigned int>(WINDOW_WIDTH), static_cast<unsigned int>(WINDOW_HEIGHT) }), "Space Invaders"),
      m_player(370.f, 530.f)
{
    m_window.setFramerateLimit(60);
}

void Application::run() {
    sf::Clock clock;

    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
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
        m_player.moveLeft(dt);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        m_player.moveRight(dt, WINDOW_WIDTH);
    }
}

void Application::render() {
    m_window.clear(sf::Color(15, 15, 30));

    sf::RectangleShape playerShape({ m_player.getWidth(), m_player.getHeight() });
    playerShape.setPosition({ m_player.getX(), m_player.getY() });
    playerShape.setFillColor(sf::Color::Cyan);
    m_window.draw(playerShape);

    m_window.display();
}