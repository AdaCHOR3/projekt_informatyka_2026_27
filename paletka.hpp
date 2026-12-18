#include <SFML\Graphics.hpp>
#pragma once

class Paletka {
    private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

    public:
    Paletka(float x = 320.f, float y = 440.f, float szerokosc = 100.f, float wysokosc = 20.f, float predkosc = 8.f);
    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target);
    float getX() const;
    float getY() const;
    float getSzerokosc() const;
    float getWysokosc() const;
    void setPosition(sf::Vector2f pos);
};