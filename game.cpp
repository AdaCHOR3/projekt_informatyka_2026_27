#include <iostream>
#include <vector>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "game.hpp"

const float WIDTH = 640.f;
const float HEIGHT = 480.f;

Game::Game() : m_paletka(), m_pilka(), m_bloki() {
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float PRZERWA = 2.f;
    const float OFFSET_Y = 50.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    //stawianie bloków
    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = (ROZMIAR_BLOKU_X + PRZERWA) * static_cast<float>(x);
            float posY = OFFSET_Y + (ROZMIAR_BLOKU_Y + PRZERWA) * static_cast<float>(y);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }
}

//ruszanie paletką
void Game::update(sf::Time dt) {
    (void)dt;

    if (m_gameOver) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }

    m_paletka.clampToBounds(WIDTH);
    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    //niszczenie bloku
    for (auto& blok : m_bloki) {
        if (blok.isDestroyed()) {
            continue;
        }

        //wyznaczenie granic pola gry, odbijanie piłki, aby nie znalazła się za ekranem
        sf::FloatRect bounds = blok.getGlobalBounds();
        float najblizszyX = std::clamp(m_pilka.getX(), bounds.position.x, bounds.position.x + bounds.size.x);
        float najblizszyY = std::clamp(m_pilka.getY(), bounds.position.y, bounds.position.y + bounds.size.y);

        float dx = m_pilka.getX() - najblizszyX;
        float dy = m_pilka.getY() - najblizszyY;

        if ((dx * dx + dy * dy) <= (m_pilka.getRadius() * m_pilka.getRadius())) {
            blok.trafienie();

            float overlapLeft = (m_pilka.getX() + m_pilka.getRadius()) - bounds.position.x;
            float overlapRight = (bounds.position.x + bounds.size.x) - (m_pilka.getX() - m_pilka.getRadius());
            float overlapTop = (m_pilka.getY() + m_pilka.getRadius()) - bounds.position.y;
            float overlapBottom = (bounds.position.y + bounds.size.y) - (m_pilka.getY() - m_pilka.getRadius());

            float minOverlapX = std::min(overlapLeft, overlapRight);
            float minOverlapY = std::min(overlapTop, overlapBottom);

            if (minOverlapX < minOverlapY) {
                m_pilka.bounceX();
            } else {
                m_pilka.bounceY();
            }

            break;
        }
    }
    //usunięcie z pamięci pojedynczego bloku
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end());
    //wygrana
    if (m_bloki.empty()) {
        std::cout << "WYGRANA!\n";
        m_gameOver = true;
    }
    //przegrana
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
}

bool Game::isGameOver() const {
    return m_gameOver;
}

void Game::reset() {
    *this = Game();
}

GameState Game::saveState() const {
    GameState s;
    s.capture(m_paletka, m_pilka, m_bloki);
    return s;
}