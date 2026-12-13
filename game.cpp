#include <iostream>
#include <vector>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "game.hpp"

const float WIDTH = 640.f;
const float HEIGHT = 480.f;

Game::Game() : m_window(), m_deltaClock(), m_paletka(), m_pilka(), m_bloki() {
    m_window.create(
        sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}),
        "Arkanoid"
    );
    m_window.setFramerateLimit(48);

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float PRZERWA = 2.f;
    const float OFFSET_Y = 50.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = (ROZMIAR_BLOKU_X + PRZERWA) * static_cast<float>(x);
            float posY = OFFSET_Y + (ROZMIAR_BLOKU_Y + PRZERWA) * static_cast<float>(y);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                m_window.close();
            }
        }
}

void Game::update(sf::Time dt) {
    (void) dt;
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

        for (auto& blok : m_bloki) {
            if (blok.isDestroyed()) {
                continue;
            }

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

        m_bloki.erase(
    std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) { return s.isDestroyed(); }),
    m_bloki.end()
    );
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            m_window.close();
        }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));
        m_paletka.draw(m_window);
        m_pilka.draw(m_window);
        for (const auto& blok : m_bloki) {
            blok.draw(m_window);
        }
        m_window.display();
    }


void Game::run() {
    
        while (m_window.isOpen()) {
            sf::Time dt = m_deltaClock.restart();
            processEvents();
            update(dt);
            render();
    }
}

