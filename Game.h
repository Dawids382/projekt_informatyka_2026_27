#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    const float SZEROKOSC = 640.f;
    const float WYSOKOSC = 480.f;

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    Game();
    void run();
};