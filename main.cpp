#include <optional>
#include <iostream>
#include <stdexcept>
#include <SFML/Graphics.hpp>
#include "game.hpp"
#include "menu.hpp"

enum class AppState { Menu, Playing, Exiting };
AppState currentState = AppState::Menu;

int main() {
    sf::RenderWindow window(sf::VideoMode({640, 480}), "Arkanoid");
    window.setFramerateLimit(48);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;

    sf::Font font;
    if (!font.openFromFile("assets/arial.ttf")) {
        throw std::runtime_error("Cannot load font");
    }

    //menu główne
    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                switch (currentState) {
                    case AppState::Menu:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                            keyPressed->scancode == sf::Keyboard::Scancode::W) {
                            menu.moveUp();
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                                 keyPressed->scancode == sf::Keyboard::Scancode::S) {
                            menu.moveDown();
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
    int selected = menu.getSelectedItem();

    //rozpoczęcie gry
    if (selected == 0) {
        game.reset();
        currentState = AppState::Playing;
    }
    //wczytywanie zapisanej gry
    else if (selected == 1) {
        GameState snapshot;
        if (snapshot.loadFromFile("savegame.txt")) {
            game.reset();   
            snapshot.apply(game.getPaletka(), game.getPilka(), game.getBloki());
            currentState = AppState::Playing;
            std::cout << "Gra wczytana!\n";
        } else {
            std::cout << "Blad: nie mozna wczytac savegame.txt\n";
        }
    }
    //wyjście
    else if (selected == 2) {
        currentState = AppState::Exiting;
    }
}
    break;
                    
    case AppState::Playing:
        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
            currentState = AppState::Menu;
        }
        //zapisanie snapshota w outpucie (pozostałość po jednym z zadań)
        else if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
            GameState snapshot = game.saveState();
            std::cout << "Snapshot: paletka x=" << snapshot.getPaddlePosition().x
            << ", pilka (" << snapshot.getBallPosition().x << ","
            << snapshot.getBallPosition().y << "), v="
            << snapshot.getBallVelocity().x << ", "
            << snapshot.getBallVelocity().y << "), bloki:"
            << snapshot.getBlocks().size() << "\n";
        }
        //zapisanie stanu gry
        else if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
            GameState snapshot;
            snapshot.capture(game.getPaletka(), game.getPilka(), game.getBloki());
            if (snapshot.saveToFile("savegame.txt")) {
                std::cout << "gra zapisana!\n";
            } else {
                std::cout << "Błąd zapisu gry!\n";
            }
        }
        break;

    case AppState::Exiting:
        break;
        }
    }
}
        
        if (currentState == AppState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                currentState = AppState::Menu;
            }
        }
        else if (currentState == AppState::Exiting) {
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
        }
        window.display();
    }

    return 0;
}
