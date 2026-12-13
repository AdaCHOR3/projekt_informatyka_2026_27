#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#include "pilka.hpp"
#include "paletka.hpp"
#include "stone.hpp"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}),
        "Arkanoid"
    );
    window.setFramerateLimit(48);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 260.f, 4.f, 3.f, 8.f);

    int licznikKlatek = 0;
    std::vector<Stone> bloki;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float PRZERWA = 2.f;
    const float OFFSET_Y = 50.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = (ROZMIAR_BLOKU_X + PRZERWA) * static_cast<float>(x);
            float posY = OFFSET_Y + (ROZMIAR_BLOKU_Y + PRZERWA) * static_cast<float>(y);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
        }

        pal.clampToBounds(WIDTH);
        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);

        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        for (auto& blok : bloki) {
            if (blok.isDestroyed()) {
                continue;
            }

            sf::FloatRect bounds = blok.getGlobalBounds();
            float najblizszyX = std::clamp(pilka.getX(), bounds.position.x, bounds.position.x + bounds.size.x);
            float najblizszyY = std::clamp(pilka.getY(), bounds.position.y, bounds.position.y + bounds.size.y);

            float dx = pilka.getX() - najblizszyX;
            float dy = pilka.getY() - najblizszyY;

            if ((dx * dx + dy * dy) <= (pilka.getRadius() * pilka.getRadius())) {
                blok.trafienie();

                float overlapLeft = (pilka.getX() + pilka.getRadius()) - bounds.position.x;
                float overlapRight = (bounds.position.x + bounds.size.x) - (pilka.getX() - pilka.getRadius());
                float overlapTop = (pilka.getY() + pilka.getRadius()) - bounds.position.y;
                float overlapBottom = (bounds.position.y + bounds.size.y) - (pilka.getY() - pilka.getRadius());

                float minOverlapX = std::min(overlapLeft, overlapRight);
                float minOverlapY = std::min(overlapTop, overlapBottom);

                if (minOverlapX < minOverlapY) {
                    pilka.bounceX();
                } else {
                    pilka.bounceY();
                }

                break;
            }
        }

        bloki.erase(
    std::remove_if(bloki.begin(), bloki.end(), [](const Stone& s) { return s.isDestroyed(); }),
    bloki.end()
    );

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
            break;
        }

        if ((licznikKlatek + 1) % 15 == 0) {
            std::cout << "x=" << pilka.getX()
                      << " y=" << pilka.getY()
                      << " vx=" << pilka.getVx()
                      << " vy=" << pilka.getVy() << std::endl;
        }
        ++licznikKlatek;

        window.clear(sf::Color(20, 20, 30));
        pal.draw(window);
        pilka.draw(window);
        for (const auto& blok : bloki) {
            blok.draw(window);
        }
        window.display();
    }

    return 0;
}