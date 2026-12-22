#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

class Menu {
private:
    static const int MAX_LICZBA_POZIOMOW = 4;
    int m_selectedItemIndex = 0;
    sf::Font m_font;
    std::vector<sf::Text> m_items;

public:
    Menu(unsigned int width, unsigned int height) {
        if (!m_font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
            std::cerr << "Blad: Nie mozna zaladowac czcionki!\n";
        }

        std::vector<std::string> labels = { "Nowa gra", "Wczytaj gre", "Wyniki", "Wyjscie" };

        for (int i = 0; i < MAX_LICZBA_POZIOMOW; ++i) {
            sf::Text text(m_font, labels[i], 36);
            text.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);

            sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                             bounds.position.y + bounds.size.y / 2.f });
            text.setPosition({ width / 2.f, height / 2.f + static_cast<float>(i) * 60.f - 90.f });

            m_items.push_back(text);
        }
    }

    void draw(sf::RenderTarget& target) const {
        for (const auto& item : m_items) {
            target.draw(item);
        }
    }

    void moveUp() {
        if (m_selectedItemIndex - 1 >= 0) {
            m_items[m_selectedItemIndex].setFillColor(sf::Color::White);
            m_selectedItemIndex--;
            m_items[m_selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    void moveDown() {
        if (m_selectedItemIndex + 1 < MAX_LICZBA_POZIOMOW) {
            m_items[m_selectedItemIndex].setFillColor(sf::Color::White);
            m_selectedItemIndex++;
            m_items[m_selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    int getSelectedItem() const {
        return m_selectedItemIndex;
    }
};
