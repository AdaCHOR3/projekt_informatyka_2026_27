#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "paletka.hpp"
#include "pilka.hpp"
#include "stone.hpp"
#include "GameState.hpp"

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const;
    void reset();
    GameState saveState() const;
    const Paletka& getPaletka() const {return m_paletka;}
    const Pilka& getPilka() const {return m_pilka;}
    const std::vector<Stone>& getBloki() const {return m_bloki;}
    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }
};