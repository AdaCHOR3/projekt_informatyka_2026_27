#include <SFML\Graphics.hpp>
#include "paletka.hpp"
#pragma once

class Pilka {
    private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

    public:
    Pilka(float x = 320.f, float y = 260.f, float vx = 4.f, float vy = 3.f, float radius = 8.f); 

    
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target);
    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
    void setState(sf::Vector2f pos, sf::Vector2f vel);
};
