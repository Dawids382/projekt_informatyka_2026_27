#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iostream>

class Wyniki {
private:
    sf::Font m_font;
    std::vector<int> m_topScores;

public:
    Wyniki() {
        if (!m_font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
            std::cerr << "Blad: Nie mozna zaladowac czcionki w Wyniki!\n";
        }
    }

    void loadTopScores(const std::string& filename = "wyniki.txt") {
        m_topScores.clear();
        std::ifstream file(filename);
        int s;
        while (file >> s) {
            m_topScores.push_back(s);
        }
        std::sort(m_topScores.rbegin(), m_topScores.rend());
        if (m_topScores.size() > 5) {
            m_topScores.resize(5);
        }
    }

    void draw(sf::RenderTarget& target) const {
        sf::Text title(m_font, "Najlepsze wyniki (ESC - powrot)", 32);
        title.setPosition({ 180.f, 80.f });
        title.setFillColor(sf::Color::Yellow);
        target.draw(title);

        if (m_topScores.empty()) {
            sf::Text empty(m_font, "Brak zapisanych wynikow", 26);
            empty.setPosition({ 260.f, 180.f });
            empty.setFillColor(sf::Color::White);
            target.draw(empty);
            return;
        }

        for (size_t i = 0; i < m_topScores.size(); ++i) {
            sf::Text row(m_font, std::to_string(i + 1) + ". " + std::to_string(m_topScores[i]) + " pkt", 28);
            row.setPosition({ 320.f, 160.f + static_cast<float>(i) * 45.f });
            row.setFillColor(sf::Color::White);
            target.draw(row);
        }
    }
};
