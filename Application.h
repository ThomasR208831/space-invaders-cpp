#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"

class Application {
public:
    Application();
    void run();

private:
    static constexpr float WINDOW_WIDTH = 800.f;
    static constexpr float WINDOW_HEIGHT = 600.f;

    void processEvents();
    void update(float dt);
    void render();

    sf::RenderWindow m_window;
    Player m_player;
};