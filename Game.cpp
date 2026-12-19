#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : m_window(sf::VideoMode({static_cast<unsigned>(SZEROKOSC), static_cast<unsigned>(WYSOKOSC)}), "Arkanoid"),
      m_paletka(SZEROKOSC / 2.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(SZEROKOSC / 2.f, 300.f, 4.f, -4.f, 8.f) {
    m_window.setFramerateLimit(60);

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        float posY = y * (ROZMIAR_BLOKU_Y + 2.f);
        int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void Game::update(sf::Time dt) {
    m_paletka.update(SZEROKOSC);
    m_pilka.update(SZEROKOSC, WYSOKOSC);
    m_pilka.collidePaddle(m_paletka);

    for (auto& blok : m_bloki) {
        if (m_pilka.collideStone(blok)) {
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) {
            return s.isDestroyed();
        }),
        m_bloki.end()
    );

    if (m_pilka.getY() - m_pilka.getRadius() > WYSOKOSC) {
        std::cout << "MISS! KONIEC GRY\n";
        m_window.close();
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));

    for (const auto& blok : m_bloki) {
        blok.draw(m_window);
    }
    m_paletka.draw(m_window);
    m_pilka.draw(m_window);

    m_window.display();
}