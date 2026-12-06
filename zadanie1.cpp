#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3 Works!");
    sf::RectangleShape prostokat(sf::Vector2f(200, 100));
    prostokat.setFillColor(sf::Color::Red);
    prostokat.setPosition({300, 400});

    sf::CircleShape kolo(50);
    kolo.setFillColor(sf::Color::Blue);
    kolo.setPosition({600, 50});

    sf::ConvexShape trojkat;
    trojkat.setPointCount(3);
    trojkat.setPoint(0, sf::Vector2f(300, 400));
    trojkat.setPoint(1, sf::Vector2f(500, 400));
    trojkat.setPoint(2, sf::Vector2f(400, 200));
    trojkat.setFillColor(sf::Color::Green);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();
        window.draw(prostokat);
        window.draw(kolo);
        window.draw(trojkat);
        window.display();
    }
}