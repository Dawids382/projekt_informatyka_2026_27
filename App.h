#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "Wyniki.h"

enum class AppState {
    Menu,
    Playing,
    Scores,
    Exiting
};

class App {
private:
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Menu m_menu;
    Game m_game;
    Wyniki m_wyniki;
    AppState m_currentState;

    void processEvents() {
        while (const std::optional event = m_window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                m_window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                handleKeyPress(keyPressed->scancode);
            }
        }
    }

    void handleKeyPress(sf::Keyboard::Scancode key) {
        if (m_currentState == AppState::Menu) {
            if (key == sf::Keyboard::Scancode::Up) {
                m_menu.moveUp();
            }
            else if (key == sf::Keyboard::Scancode::Down) {
                m_menu.moveDown();
            }
            else if (key == sf::Keyboard::Scancode::Enter) {
                int selected = m_menu.getSelectedItem();
                if (selected == 0) {
                    m_game.reset();
                    m_currentState = AppState::Playing;
                }
                else if (selected == 1) {
                    if (m_game.loadState("zapis.txt")) {
                        std::cout << "Gra wczytana!\n";
                        m_currentState = AppState::Playing;
                    } else {
                        std::cout << "Blad: Brak pliku zapis.txt!\n";
                    }
                }
                else if (selected == 2) {
                    m_wyniki.loadTopScores("wyniki.txt");
                    m_currentState = AppState::Scores;
                }
                else if (selected == 3) {
                    m_currentState = AppState::Exiting;
                    m_window.close();
                }
            }
        }
        else if (m_currentState == AppState::Playing) {
            if (key == sf::Keyboard::Scancode::Escape) {
                m_currentState = AppState::Menu;
            }
            else if (key == sf::Keyboard::Scancode::F5) {
                if (m_game.saveState("zapis.txt")) {
                    std::cout << "Gra zapisana!\n";
                } else {
                    std::cout << "Blad podczas zapisu gry!\n";
                }
            }
        }
        else if (m_currentState == AppState::Scores) {
            if (key == sf::Keyboard::Scancode::Escape) {
                m_currentState = AppState::Menu;
            }
        }
    }

    void update(sf::Time dt) {
        if (m_currentState == AppState::Playing) {
            m_game.update(dt);
            if (m_game.isGameOver()) {
                m_currentState = AppState::Menu;
            }
        }
    }

    void render() {
        m_window.clear(sf::Color(20, 20, 30));

        if (m_currentState == AppState::Menu) {
            m_menu.draw(m_window);
        }
        else if (m_currentState == AppState::Playing) {
            m_game.render(m_window);
        }
        else if (m_currentState == AppState::Scores) {
            m_wyniki.draw(m_window);
        }

        m_window.display();
    }

public:
    App()
        : m_window(sf::VideoMode({800, 600}), "Arkanoid"),
          m_menu(m_window.getSize().x, m_window.getSize().y),
          m_currentState(AppState::Menu) {
        m_window.setFramerateLimit(60);
    }

    void run() {
        while (m_window.isOpen()) {
            sf::Time dt = m_deltaClock.restart();
            processEvents();
            update(dt);
            render();
        }
    }
};
