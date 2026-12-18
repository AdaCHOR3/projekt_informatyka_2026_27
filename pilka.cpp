#include <SFML\Graphics.hpp>
#include "paletka.hpp"
#include "pilka.hpp"
#include <cmath>

Pilka::Pilka(float x, float y, float vx, float vy, float radius) : x(x), y(y), vx(vx), vy(vy), radius(radius) {
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    y = y + vy;
    x = x + vx;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
    (void)height;

    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
        shape.setPosition({x, y});
    }

    else if (x + radius >= width) {
        x = width - radius;
        bounceX();
        shape.setPosition({x, y});
    }

    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
        shape.setPosition({x, y});
    }
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();
    float gornaKrawedz = palY - palH / 2.f;
    bool wPoziomieNadPaletka = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool dotykaOdGory = ((y + radius) >= gornaKrawedz) && ((y - radius) < gornaKrawedz);
    if (wPoziomieNadPaletka && dotykaOdGory) {
        vy = -std::abs(vy);
        y = gornaKrawedz - radius;
        shape.setPosition({x, y});
        return true;
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

float Pilka::getX() const {
    return x;
}

float Pilka::getY() const {
    return y;
}

float Pilka::getVx() const {
    return vx;
}

float Pilka::getVy() const {
    return vy;
}

float Pilka::getRadius() const {
    return radius;
}

void Pilka::setState(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}