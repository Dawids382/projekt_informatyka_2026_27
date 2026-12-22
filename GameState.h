#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& stones) {
        paddlePosition = { paletka.getX(), paletka.getY() };
        ballPosition = { pilka.getX(), pilka.getY() };
        ballVelocity = { pilka.getVX(), pilka.getVY() };

        blocks.clear();
        for (const auto& s : stones) {
            if (!s.isDestroyed()) {
                sf::Vector2f pos = s.getPosition();
                blocks.push_back({ pos.x, pos.y, s.getHP() });
            }
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) return false;

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string label;
        if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) return false;
        if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) return false;

        int blocksCount = 0;
        if (!(file >> label >> blocksCount)) return false;

        blocks.clear();
        for (int i = 0; i < blocksCount; ++i) {
            float x, y;
            int hp;
            if (file >> x >> y >> hp) {
                blocks.push_back({ x, y, hp });
            }
        }

        file.close();
        return true;
    }

    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const {
        p.setPosition(paddlePosition);
        b.reset(ballPosition, ballVelocity);

        stones.clear();
        for (const auto& data : blocks) {
            stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
        }
    }
};
