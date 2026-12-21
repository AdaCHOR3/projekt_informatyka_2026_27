#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "stone.hpp"

using Catch::Approx;

static Stone makeStone(int hp) {
    return Stone({10.f, 20.f}, {Stone::SZEROKOSC, Stone::WYSOKOSC}, hp);
}

TEST_CASE("Stone: stan poczatkowy", "[stone]") {
    Stone s = makeStone(3);
    CHECK(s.getHP() == 3);
    CHECK_FALSE(s.isDestroyed());
    CHECK(s.getPosition().x == Approx(10.f));
    CHECK(s.getPosition().y == Approx(20.f));
    CHECK(s.getSize().x == Approx(Stone::SZEROKOSC));
    CHECK(s.getSize().y == Approx(Stone::WYSOKOSC));
}

TEST_CASE("Stone: kolor zalezy od punktow zycia", "[stone]") {
    CHECK(makeStone(1).getFillColor() == sf::Color::Red);
    CHECK(makeStone(2).getFillColor() == sf::Color::Yellow);
    CHECK(makeStone(3).getFillColor() == sf::Color::Blue);
}

TEST_CASE("Stone: trafienie zmniejsza HP i zmienia kolor", "[stone]") {
    Stone s = makeStone(3);

    s.trafienie();
    CHECK(s.getHP() == 2);
    CHECK_FALSE(s.isDestroyed());
    CHECK(s.getFillColor() == sf::Color::Yellow);

    s.trafienie();
    CHECK(s.getHP() == 1);
    CHECK_FALSE(s.isDestroyed());
    CHECK(s.getFillColor() == sf::Color::Red);
}

TEST_CASE("Stone: zniszczenie po wyzerowaniu HP", "[stone]") {
    Stone s = makeStone(1);
    s.trafienie();
    CHECK(s.getHP() == 0);
    CHECK(s.isDestroyed());
    CHECK(s.getFillColor() == sf::Color::Transparent);
}

TEST_CASE("Stone: trafienie zniszczonego klocka nie zmienia HP", "[stone]") {
    Stone s = makeStone(1);
    s.trafienie();
    REQUIRE(s.isDestroyed());
    s.trafienie();
    s.trafienie();
    CHECK(s.getHP() == 0);
    CHECK(s.isDestroyed());
}

TEST_CASE("Stone: klocek 3-zyciowy wymaga trzech trafien", "[stone]") {
    Stone s = makeStone(3);
    s.trafienie();
    s.trafienie();
    CHECK_FALSE(s.isDestroyed());
    s.trafienie();
    CHECK(s.isDestroyed());
}