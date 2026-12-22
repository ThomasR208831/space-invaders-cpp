#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"

class Application {
public:
    Application();
    void run();

private:
    void processEvents();
    void update(float dt);
    void render();
    void updateWindowTitle();

    sf::RenderWindow m_window;
    Game m_game;
};