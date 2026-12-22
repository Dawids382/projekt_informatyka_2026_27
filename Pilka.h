#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
private:
    float x, y, vx, vy, radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sradius)
        : x(sx), y(sy), vx(svx), vy(svy), radius(sradius >= 0.f ? sradius : 1.f) {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }
    float getX() const { return x; }
    float getVX() const { return vx; }
    float getVY() const { return vy; }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    void przesun() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void collideWalls(float width, float height) {
        if (x + radius >= width || x - radius <= 0.f) odbijX();
        if (y - radius <= 0.f) odbijY();
    }

    void update(float width, float height) {
        przesun();
        collideWalls(width, height);
    }

    void odbijX() { vx = -vx; }
    void odbijY() { vy = -vy; }
    void draw(sf::RenderTarget& target) const { target.draw(shape); }

    bool collidePaddle(const Paletka& p) {
        float palTop = p.getY() - p.getwysokosc() / 2.f;
        float palBottom = p.getY() + p.getwysokosc() / 2.f;
        float palLeft = p.getX() - p.getszerokosc() / 2.f;
        float palRight = p.getX() + p.getszerokosc() / 2.f;

        if (vy > 0.f &&
            y + radius >= palTop && y - radius <= palBottom &&
            x + radius >= palLeft && x - radius <= palRight) {
            vy = -std::abs(vy);
            y = palTop - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    bool collideStone(Stone& s) {
        if (s.isDestroyed()) return false;

        if (shape.getGlobalBounds().findIntersection(s.getGlobalBounds()).has_value()) {
            s.trafienie();
            odbijY();
            return true;
        }
        return false;
    }

    float getY() const { return y; }
    float getRadius() const { return radius; }
};
