#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "pilka.hpp"
#include "paletka.hpp"

using Catch::Approx;

TEST_CASE("Pilka: wartosci domyslne", "[pilka]") {
    Pilka b;
    CHECK(b.getX() == Approx(320.f));
    CHECK(b.getY() == Approx(260.f));
    CHECK(b.getVx() == Approx(4.f));
    CHECK(b.getVy() == Approx(3.f));
    CHECK(b.getRadius() == Approx(8.f));
}

TEST_CASE("Pilka: move przesuwa o wektor predkosci", "[pilka]") {
    Pilka b(100.f, 100.f, 2.f, -5.f, 8.f);
    b.move();
    CHECK(b.getX() == Approx(102.f));
    CHECK(b.getY() == Approx(95.f));
    b.move();
    CHECK(b.getX() == Approx(104.f));
    CHECK(b.getY() == Approx(90.f));
}

TEST_CASE("Pilka: bounceX / bounceY odwracaja skladowe", "[pilka]") {
    Pilka b(100.f, 100.f, 2.f, -5.f, 8.f);
    b.bounceX();
    CHECK(b.getVx() == Approx(-2.f));
    CHECK(b.getVy() == Approx(-5.f));
    b.bounceY();
    CHECK(b.getVy() == Approx(5.f));
    b.bounceY();
    b.bounceX();
    CHECK(b.getVx() == Approx(2.f));
    CHECK(b.getVy() == Approx(-5.f));
}

TEST_CASE("Pilka: kolizje ze scianami", "[pilka][sciany]") {
    const float W = 640.f, H = 480.f;

    SECTION("lewa sciana") {
        Pilka b(5.f, 200.f, -4.f, 3.f, 8.f);
        b.collideWalls(W, H);
        CHECK(b.getX() == Approx(8.f));
        CHECK(b.getVx() == Approx(4.f));
        CHECK(b.getVy() == Approx(3.f));
    }
    SECTION("prawa sciana") {
        Pilka b(635.f, 200.f, 4.f, 3.f, 8.f);
        b.collideWalls(W, H);
        CHECK(b.getX() == Approx(632.f));
        CHECK(b.getVx() == Approx(-4.f));
    }
    SECTION("gorna sciana") {
        Pilka b(200.f, 5.f, 4.f, -3.f, 8.f);
        b.collideWalls(W, H);
        CHECK(b.getY() == Approx(8.f));
        CHECK(b.getVy() == Approx(3.f));
        CHECK(b.getVx() == Approx(4.f));
    }
    SECTION("dolna krawedz NIE odbija pilki (przegrana)") {
        Pilka b(200.f, 475.f, 4.f, 3.f, 8.f);
        b.collideWalls(W, H);
        CHECK(b.getY() == Approx(475.f));
        CHECK(b.getVy() == Approx(3.f));
    }
    SECTION("srodek planszy - brak zmian") {
        Pilka b(320.f, 240.f, 4.f, 3.f, 8.f);
        b.collideWalls(W, H);
        CHECK(b.getX() == Approx(320.f));
        CHECK(b.getY() == Approx(240.f));
        CHECK(b.getVx() == Approx(4.f));
        CHECK(b.getVy() == Approx(3.f));
    }
    SECTION("rog - odbicie w obu osiach") {
        Pilka b(3.f, 3.f, -4.f, -3.f, 8.f);
        b.collideWalls(W, H);
        CHECK(b.getX() == Approx(8.f));
        CHECK(b.getY() == Approx(8.f));
        CHECK(b.getVx() == Approx(4.f));
        CHECK(b.getVy() == Approx(3.f));
    }
}

TEST_CASE("Pilka: kolizja z paletka", "[pilka][paletka]") {
    Paletka p;  // (320, 440), 100x20 -> gorna krawedz y = 430, x w [270, 370]

    SECTION("trafienie od gory odbija pilke w gore") {
        Pilka b(320.f, 425.f, 1.f, 3.f, 8.f);
        CHECK(b.collidePaddle(p));
        CHECK(b.getVy() == Approx(-3.f));
        CHECK(b.getVx() == Approx(1.f));
        CHECK(b.getY() == Approx(430.f - 8.f));  // pilka "siedzi" na paletce
    }
    SECTION("pilka juz lecaca w gore nadal leci w gore (brak 'przyklejenia')") {
        Pilka b(320.f, 425.f, 1.f, -3.f, 8.f);
        CHECK(b.collidePaddle(p));
        CHECK(b.getVy() == Approx(-3.f));
    }
    SECTION("pilka obok paletki - brak kolizji") {
        Pilka b(200.f, 425.f, 1.f, 3.f, 8.f);
        CHECK_FALSE(b.collidePaddle(p));
        CHECK(b.getVy() == Approx(3.f));
    }
    SECTION("pilka daleko nad paletka - brak kolizji") {
        Pilka b(320.f, 300.f, 1.f, 3.f, 8.f);
        CHECK_FALSE(b.collidePaddle(p));
    }
    SECTION("pilka pod gorna krawedzia (przeleciala) - brak kolizji") {
        Pilka b(320.f, 445.f, 1.f, 3.f, 8.f);
        CHECK_FALSE(b.collidePaddle(p));
    }
    SECTION("brzegi paletki liczone jako trafienie") {
        Pilka left(270.f, 425.f, 0.f, 3.f, 8.f);
        Pilka right(370.f, 425.f, 0.f, 3.f, 8.f);
        CHECK(left.collidePaddle(p));
        CHECK(right.collidePaddle(p));
    }
}

TEST_CASE("Pilka: setState", "[pilka]") {
    Pilka b;
    b.setState({11.f, 22.f}, {-1.f, 2.f});
    CHECK(b.getX() == Approx(11.f));
    CHECK(b.getY() == Approx(22.f));
    CHECK(b.getVx() == Approx(-1.f));
    CHECK(b.getVy() == Approx(2.f));
}