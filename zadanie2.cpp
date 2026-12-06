#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3 Works!");
    sf::RectangleShape prostokat(sf::Vector2f(200, 100));
    prostokat.setFillColor(sf::Color::White);
    prostokat.setPosition({300, 400});

    sf::CircleShape kolo(100);
    kolo.setFillColor(sf::Color::Green);
    kolo.setPosition({500, 75});

    sf::ConvexShape trojkat;
    trojkat.setPointCount(3);
    trojkat.setPoint(0, sf::Vector2f(300, 400));
    trojkat.setPoint(1, sf::Vector2f(500, 400));
    trojkat.setPoint(2, sf::Vector2f(400, 300));
    trojkat.setFillColor(sf::Color(112, 25, 19, 255));

    sf::RectangleShape ziemia(sf::Vector2f(800, 150));
    ziemia.setFillColor(sf::Color(54, 35, 33, 255));
    ziemia.setPosition({0, 450});

    sf::RectangleShape niebo(sf::Vector2f(800, 500));
    niebo.setFillColor(sf::Color(68, 181, 219, 255));
    niebo.setPosition({0, 0});

    sf::RectangleShape pien(sf::Vector2f(50, 450));
    pien.setFillColor(sf::Color(242, 220, 218, 255));
    pien.setPosition({575, 90});

    sf::RectangleShape drzwi(sf::Vector2f(50, 40));
    drzwi.setFillColor(sf::Color(20, 18, 18, 255));
    drzwi.setPosition({375, 460});

    sf::RectangleShape okno1(sf::Vector2f(25, 25));
    okno1.setFillColor(sf::Color(102, 204, 201));
    okno1.setPosition({320, 450});

    sf::RectangleShape okno2(okno1);
    okno2.setPosition({450, 450});

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();
        window.draw(niebo);
        window.draw(ziemia);
        window.draw(prostokat);
        window.draw(drzwi);
        window.draw(okno1);
        window.draw(okno2);
        window.draw(trojkat);
        window.draw(pien);
        window.draw(kolo);
        window.display();
    }
}