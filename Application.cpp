#include "Application.h"
#include <optional>

Application::Application()
    : m_window(sf::VideoMode({800, 600}), "Space Invaders")
{
    m_window.setFramerateLimit(60);
}

    void Application::run() {
        sf::Clock clock;

        while (m_window.isOpen()){
            float dt = clock.restart().asSeconds();
            processEvents();
            update(dt);
            render();
        }
    }

    void Application::processEvents(){
        while (const std::optional event = m_window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                m_window.close();
            }
        }
    }

    void Application::update(float dt){
        (void)dt;
    }
    void Application::render() {
        m_window.clear(sf::Color(15, 15, 30));
        m_window.display();
    }