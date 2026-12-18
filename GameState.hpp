#include <SFML/Graphics.hpp>
#include "pilka.hpp"
#include "paletka.hpp"
#include "stone.hpp"
#include <string>
#include <vector>
#pragma once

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
    void capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& bricks);
    sf::Vector2f getPaddlePosition() const {return paddlePosition;}
    sf::Vector2f getBallPosition() const {return ballPosition;}
    sf::Vector2f getBallVelocity() const {return ballVelocity;}
    const std::vector<BlockData>& getBlocks() const {return blocks;}
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paddle, Pilka& ball, std::vector<Stone>& stones) const;
};