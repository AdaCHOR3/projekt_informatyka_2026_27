#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3 Works!");
    sf::RectangleShape belka(sf::Vector2f(150, 20));
    belka.setFillColor(sf::Color::Yellow);
    belka.setOrigin({75, 10});
    belka.setPosition({400, 300});
    belka.setRotation(sf::degrees(45));

    sf::RectangleShape belka2(sf::Vector2f(150, 20));
    belka2.setFillColor(sf::Color::Green);
    belka2.setOrigin({75, 10});
    belka2.setPosition({250, 300});
    belka2.setRotation(sf::degrees(135));
    belka2.setScale({2, 2});

    sf::CircleShape kolko(75);
    kolko.setFillColor(sf::Color::Blue);
    kolko.setPosition({250, 300});

    sf::RectangleShape kreska({300, 5});
    kreska.rotate(sf::degrees(-15));
    kreska.setPosition({175, 425});

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();
        window.draw(belka);
        window.draw(belka2);
        window.draw(kolko);
        window.draw(kreska);
        window.display();
    }
}