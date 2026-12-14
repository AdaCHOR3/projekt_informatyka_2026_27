#include <optional>
#include <stdexcept>
#include <SFML/Graphics.hpp>
#include "game.hpp"
#include "menu.hpp"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    // Rozmiar okna = rozmiar planszy używany w Game (640x480)
    sf::RenderWindow window(sf::VideoMode({640, 480}), "Arkanoid");
    window.setFramerateLimit(48);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    // Prosty ekran "Wyniki" (placeholder)
    sf::Font font;
    if (!font.openFromFile("assets/arial.ttf")) {
        throw std::runtime_error("Cannot load font");
    }
    sf::Text scoresText(font, "Wyniki - wkrotce\n\nESC - powrot do menu", 28);
    scoresText.setPosition({120.f, 180.f});

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        // --- Zdarzenia ---
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                switch (currentState) {
                    case GameState::Menu:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                            keyPressed->scancode == sf::Keyboard::Scancode::W) {
                            menu.moveUp();
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                                 keyPressed->scancode == sf::Keyboard::Scancode::S) {
                            menu.moveDown();
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                            if (menu.getSelectedItem() == 0) {
                                game.reset();
                                currentState = GameState::Playing;
                            }
                            else if (menu.getSelectedItem() == 1) {
                                currentState = GameState::Scores;
                            }
                            else if (menu.getSelectedItem() == 2) {
                                currentState = GameState::Exiting;
                            }
                        }
                        break;

                    case GameState::Playing:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                            currentState = GameState::Menu;
                        }
                        break;

                    case GameState::Scores:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                            keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                            currentState = GameState::Menu;
                        }
                        break;

                    case GameState::Exiting:
                        break;
                }
            }
        }

        // --- Logika ---
        if (currentState == GameState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                currentState = GameState::Menu;
            }
        }
        else if (currentState == GameState::Exiting) {
            window.close();
        }

        // --- Rysowanie ---
        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu) {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing) {
            game.render(window);
        }
        else if (currentState == GameState::Scores) {
            window.draw(scoresText);
        }
        window.display();
    }

    return 0;
}
