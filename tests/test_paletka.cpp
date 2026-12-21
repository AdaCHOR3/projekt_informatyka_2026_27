#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "paletka.hpp"

using Catch::Approx;

TEST_CASE("Paletka: wartosci domyslne", "[paletka]") {
    Paletka p;
    CHECK(p.getX() == Approx(320.f));
    CHECK(p.getY() == Approx(440.f));
    CHECK(p.getSzerokosc() == Approx(100.f));
    CHECK(p.getWysokosc() == Approx(20.f));
}

TEST_CASE("Paletka: ruch w lewo i w prawo", "[paletka]") {
    Paletka p;  // predkosc = 8
    p.moveLeft();
    CHECK(p.getX() == Approx(312.f));
    p.moveRight();
    p.moveRight();
    CHECK(p.getX() == Approx(328.f));
    CHECK(p.getY() == Approx(440.f));  // Y sie nie zmienia
}

TEST_CASE("Paletka: clampToBounds", "[paletka]") {
    Paletka p;  // szerokosc 100 -> polowa 50

    SECTION("lewa krawedz") {
        p.setPosition({10.f, 440.f});
        p.clampToBounds(640.f);
        CHECK(p.getX() == Approx(50.f));
    }
    SECTION("prawa krawedz") {
        p.setPosition({630.f, 440.f});
        p.clampToBounds(640.f);
        CHECK(p.getX() == Approx(590.f));
    }
    SECTION("pozycja w granicach - bez zmian") {
        p.setPosition({200.f, 440.f});
        p.clampToBounds(640.f);
        CHECK(p.getX() == Approx(200.f));
    }
}

TEST_CASE("Paletka: wielokrotny ruch + clamp nie wychodzi poza ekran", "[paletka]") {
    Paletka p;
    for (int i = 0; i < 200; ++i) {
        p.moveLeft();
        p.clampToBounds(640.f);
    }
    CHECK(p.getX() == Approx(50.f));
    for (int i = 0; i < 200; ++i) {
        p.moveRight();
        p.clampToBounds(640.f);
    }
    CHECK(p.getX() == Approx(590.f));
}

TEST_CASE("Paletka: setPosition", "[paletka]") {
    Paletka p;
    p.setPosition({123.f, 456.f});
    CHECK(p.getX() == Approx(123.f));
    CHECK(p.getY() == Approx(456.f));
}

TEST_CASE("Paletka: konstruktor z parametrami", "[paletka]") {
    Paletka p(10.f, 20.f, 30.f, 40.f, 5.f);
    CHECK(p.getX() == Approx(10.f));
    CHECK(p.getY() == Approx(20.f));
    CHECK(p.getSzerokosc() == Approx(30.f));
    CHECK(p.getWysokosc() == Approx(40.f));
    p.moveRight();
    CHECK(p.getX() == Approx(15.f));
}