#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"

class Game {
private:
    const float m_width = 800.f;
    const float m_height = 600.f;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (m_width - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_isGameOver = false;
    int m_score = 0; 

    void initLevel();

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target) const;
    bool isGameOver() const { return m_isGameOver; }
    int getScore() const { return m_score; }

    bool saveState(const std::string& filename) const;
    bool loadState(const std::string& filename);
    void saveScore(const std::string& filename = "wyniki.txt") const;
};
