#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x, y, szerokosc, wysokosc, vx;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float sszerokosc, float swysokosc, float svx)
        : x(sx), y(sy), szerokosc(sszerokosc), wysokosc(swysokosc), vx(svx) {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Cyan);
    }
    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition({x, y});
    }

    void moveLeft() { x -= vx; shape.setPosition({x, y}); }
    void moveRight() { x += vx; shape.setPosition({x, y}); }

    void clampToBounds(float width) {
        if (x - szerokosc / 2.f < 0.f) x = szerokosc / 2.f;
        if (x + szerokosc / 2.f > width) x = width - szerokosc / 2.f;
        shape.setPosition({x, y});
    }

    void update(float windowWidth) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            moveRight();
        }
        clampToBounds(windowWidth);
    }

    void draw(sf::RenderTarget& target) const { target.draw(shape); }
    float getX() const { return x; }
    float getY() const { return y; }
    float getszerokosc() const { return szerokosc; }
    float getwysokosc() const { return wysokosc; }
};
