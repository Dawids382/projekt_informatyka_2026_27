#include "Game.h"
#include <iostream>
#include <algorithm>
#include <fstream>

Game::Game()
    : m_paletka(m_width / 2.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(m_width / 2.f, 350.f, 4.f, -4.f, 8.f) {
    initLevel();
}

void Game::initLevel() {
    m_bloki.clear();
    m_isGameOver = false;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        float posY = y * (ROZMIAR_BLOKU_Y + 2.f);
        int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::reset() {
    m_paletka = Paletka(m_width / 2.f, 550.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(m_width / 2.f, 350.f, 4.f, -4.f, 8.f);
    m_score = 0;
    initLevel();
}

void Game::update(sf::Time dt) {
    if (m_isGameOver) return;

    m_paletka.update(m_width);
    m_pilka.update(m_width, m_height);
    m_pilka.collidePaddle(m_paletka);

    for (auto& blok : m_bloki) {
        if (m_pilka.collideStone(blok)) {
            m_score += 1;
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) {
            return s.isDestroyed();
        }),
        m_bloki.end()
    );

    if (m_pilka.getY() - m_pilka.getRadius() > m_height) {
        std::cout << "MISS! KONIEC GRY. Wynik: " << m_score << "\n";
        saveScore("wyniki.txt");
        m_isGameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) const {
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::saveState(const std::string& filename) const {
    GameState state;
    state.capture(m_paletka, m_pilka, m_bloki);
    return state.saveToFile(filename);
}

bool Game::loadState(const std::string& filename) {
    GameState state;
    if (!state.loadFromFile(filename)) {
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki, { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y });
    m_isGameOver = false;
    return true;
}

void Game::saveScore(const std::string& filename) const {
    if (m_score <= 0) return;
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << m_score << "\n";
        file.close();
    }
}
