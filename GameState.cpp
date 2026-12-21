#include "GameState.hpp"
#include <fstream>
#include <utility>

//ujęcie stanu gry - pozycji paletki, piłki, jej prędkości i stan bloków
void GameState::capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& bricks) {
    paddlePosition = {paddle.getX(), paddle.getY()};
    ballPosition   = {ball.getX(),   ball.getY()};
    ballVelocity   = {ball.getVx(),  ball.getVy()};

    blocks.clear();
    blocks.reserve(bricks.size());
    for (const auto& b : bricks) {
        sf::Vector2f pos = b.getPosition();
        blocks.push_back({pos.x, pos.y, b.getHP()});
    }
}

//zapisywanie stanu gry do pliku
bool GameState::saveToFile(const std::string& filename) {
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

//odczytywanie stanu gry z pliku
bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label;
    sf::Vector2f paddle, ballPos, ballVel;

    if (!(file >> label >> paddle.x >> paddle.y) || label != "PADDLE") {
        return false;
    }
    if (!(file >> label >> ballPos.x >> ballPos.y >> ballVel.x >> ballVel.y) || label != "BALL") {
        return false;
    }

    int count = 0;
    if (!(file >> label >> count) || label != "BLOCKS_COUNT" || count < 0) {
        return false;
    }

    std::vector<BlockData> loaded;
    loaded.reserve(count);
    for (int i = 0; i < count; ++i) {
        BlockData b;
        if (!(file >> b.x >> b.y >> b.hp) || b.hp < 1 || b.hp > 3) {
            return false;
        }
        loaded.push_back(b);
    }

    paddlePosition = paddle;
    ballPosition   = ballPos;
    ballVelocity   = ballVel;
    blocks         = std::move(loaded);
    return true;
}

//wczytywanie stanu gry
void GameState::apply(Paletka& paddle, Pilka& ball, std::vector<Stone>& stones) const {
    paddle.setPosition(paddlePosition);
    ball.setState(ballPosition, ballVelocity);

    stones.clear();
    stones.reserve(blocks.size());
    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f{data.x, data.y},
                            sf::Vector2f{Stone::SZEROKOSC, Stone::WYSOKOSC},
                            data.hp);
    }
}