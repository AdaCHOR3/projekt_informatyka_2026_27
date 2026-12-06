#include <SFML/Graphics.hpp>
#include <iostream>
#include "pilka.hpp"
#include "paletka.hpp"
#include "stone.hpp"




int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}), "Arkanoid test");
    window.setFramerateLimit(48);
    
    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);


    int licznikKlatek = 8;
    float posX = 0;
    float posY = 0;
    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) *2.f) / ILOSC_KOLUMN;

    for (int y=0; y<ILOSC_KOLUMN; y++) {
        for (int x=0; x<ILOSC_WIERSZY; x++) {
            float posX = (ROZMIAR_BLOKU_X + 2.f) * static_cast<float>(x);
            float posY = ROZMIAR_BLOKU_Y * static_cast<float>(y) - 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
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
        if (pilka.collidePaddle (pal)) { 
            std::cout << "HIT PADDLE\n"; 
        }
        if (pilka.getY() - pilka.getRadius() > HEIGHT) { 
            std::cout << "MISS! KONIEC GRY\n"; 
            window.close();
            break;
        }
        if (licznikKlatek + 1 % 15 == 0) {
            std::cout << "x=" << pilka.getX() << " y=" << pilka.getY() << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
        }
        window.clear(sf::Color(20,20,30));
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }
    return 0;
}