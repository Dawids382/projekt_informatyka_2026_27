#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    const float m_width = 800.f;
    const float m_height = 600.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_isGameOver = false;

    void initLevel();

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target) const;
    bool isGameOver() const { return m_isGameOver; }
};
