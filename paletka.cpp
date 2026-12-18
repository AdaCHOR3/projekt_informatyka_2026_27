#include <SFML/Graphics.hpp>
#include "paletka.hpp"



Paletka::Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc) : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), predkosc(predkosc) {
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Yellow);
}

void Paletka::moveLeft() {
    x = x - predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x = x + predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    float polowa = szerokosc / 2;
    if(x - polowa < 0){
        x = polowa;
        shape.setPosition({x, y});
    }
    if(x + polowa > width){
        x = width - polowa;
        shape.setPosition({x, y});
    }
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

float Paletka::getX() const {
    return x;
}

float Paletka::getY() const {
    return y;
}

float Paletka::getSzerokosc() const {
    return szerokosc;
}

float Paletka::getWysokosc() const {
    return wysokosc;
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}