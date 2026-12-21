#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <algorithm>
#include "game.hpp"

using Catch::Approx;


namespace {
const sf::Time DT = sf::milliseconds(16);

int countWithHp(const Game& g, int hp) {
    return static_cast<int>(std::count_if(g.getBloki().begin(), g.getBloki().end(),
                                          [hp](const Stone& s) { return s.getHP() == hp; }));
}
}

TEST_CASE("Game: poczatkowy uklad klockow", "[game]") {
    Game g;
    CHECK_FALSE(g.isGameOver());
    CHECK(g.getBloki().size() == 6 * 7);

    // wiersz 0 -> 3 HP, wiersze 1-2 -> 2 HP, wiersze 3-6 -> 1 HP
    CHECK(countWithHp(g, 3) == 6);
    CHECK(countWithHp(g, 2) == 12);
    CHECK(countWithHp(g, 1) == 24);
}

TEST_CASE("Game: klocki mieszcza sie w szerokosci okna", "[game]") {
    Game g;
    for (const auto& b : g.getBloki()) {
        auto r = b.getGlobalBounds();
        CHECK(r.position.x >= 0.f);
        CHECK(r.position.x + r.size.x <= 642.f + 0.01f);
    }
}

TEST_CASE("Game: spadniecie pilki konczy gre", "[game]") {
    Game g;
    g.getPilka().setState({320.f, 600.f}, {0.f, 3.f});
    g.update(DT);
    CHECK(g.isGameOver());
}

TEST_CASE("Game: po game over update nic nie zmienia", "[game]") {
    Game g;
    g.getPilka().setState({320.f, 600.f}, {0.f, 3.f});
    g.update(DT);
    REQUIRE(g.isGameOver());

    float y = g.getPilka().getY();
    g.update(DT);
    CHECK(g.getPilka().getY() == Approx(y));
}

TEST_CASE("Game: zwykly krok przesuwa pilke", "[game]") {
    Game g;
    g.getPilka().setState({320.f, 260.f}, {4.f, 3.f});
    g.update(DT);
    CHECK(g.getPilka().getX() == Approx(324.f));
    CHECK(g.getPilka().getY() == Approx(263.f));
    CHECK_FALSE(g.isGameOver());
}

TEST_CASE("Game: odbicie od sciany w petli gry", "[game]") {
    Game g;
    g.getPilka().setState({5.f, 260.f}, {-4.f, 3.f});
    g.update(DT);
    CHECK(g.getPilka().getVx() == Approx(4.f));
}

TEST_CASE("Game: odbicie od paletki w petli gry", "[game]") {
    Game g;
    // paletka (320,440) -> gorna krawedz 430; pilka po ruchu y=428
    g.getPilka().setState({320.f, 425.f}, {0.f, 3.f});
    g.update(DT);
    CHECK(g.getPilka().getVy() < 0.f);
    CHECK_FALSE(g.isGameOver());
}

TEST_CASE("Game: trafienie klocka od dolu zmniejsza HP i odbija pilke", "[game]") {
    Game g;
    // Klocek [0,0] ma x in [0,105], y in [50,75], 3 HP.
    // Pilka po ruchu: (50, 77) -> styka sie z dolna krawedzia klocka.
    g.getPilka().setState({50.f, 80.f}, {0.f, -3.f});
    g.update(DT);

    CHECK(g.getPilka().getVy() > 0.f);          // odbita w dol
    CHECK(countWithHp(g, 3) == 5);              // jeden klocek 3HP stracil zycie
    CHECK(countWithHp(g, 2) == 13);
    CHECK(g.getBloki().size() == 42);           // jeszcze nie zniszczony
}

TEST_CASE("Game: klocek 1HP znika po trafieniu", "[game]") {
    Game g;
    // Ostatni wiersz (y=6): posY = 50 + 27*6 = 212, wysokosc 25 -> [212, 237]
    // Pilka pod klockiem pierwszej kolumny
    g.getPilka().setState({50.f, 242.f}, {0.f, -3.f});
    g.update(DT);

    CHECK(g.getBloki().size() == 41);
    CHECK(countWithHp(g, 1) == 23);
}

TEST_CASE("Game: boczne trafienie odbija w osi X", "[game]") {
    Game g;
    // Jeden izolowany klocek: x in [300, 405], y in [200, 225], 2 HP.
    g.getBloki().clear();
    g.getBloki().emplace_back(sf::Vector2f{300.f, 200.f},
                              sf::Vector2f{Stone::SZEROKOSC, Stone::WYSOKOSC}, 2);
    // Pilka z lewej strony leci poziomo w prawo; po ruchu x=294 (dotyka lewej krawedzi).
    g.getPilka().setState({290.f, 212.f}, {4.f, 0.f});
    g.update(DT);

    CHECK(g.getPilka().getVx() < 0.f);
    CHECK(g.getPilka().getVy() == Approx(0.f));
    REQUIRE(g.getBloki().size() == 1);
    CHECK(g.getBloki().front().getHP() == 1);
}

TEST_CASE("Game: zniszczenie wszystkich klockow = wygrana", "[game]") {
    Game g;
    g.getBloki().clear();
    g.getPilka().setState({320.f, 260.f}, {4.f, 3.f});
    g.update(DT);
    CHECK(g.isGameOver());
}

TEST_CASE("Game: reset przywraca stan poczatkowy", "[game]") {
    Game g;
    g.getBloki().clear();
    g.getPilka().setState({1.f, 600.f}, {0.f, 3.f});
    g.update(DT);
    REQUIRE(g.isGameOver());

    g.reset();
    CHECK_FALSE(g.isGameOver());
    CHECK(g.getBloki().size() == 42);
    CHECK(g.getPilka().getX() == Approx(320.f));
    CHECK(g.getPilka().getY() == Approx(260.f));
    CHECK(g.getPaletka().getX() == Approx(320.f));
}

TEST_CASE("Game: saveState + apply odtwarzaja stan", "[game][gamestate]") {
    Game g;
    g.getPaletka().setPosition({150.f, 440.f});
    g.getPilka().setState({200.f, 300.f}, {-3.f, -2.f});
    g.getBloki().front().trafienie();  // 3 -> 2 HP

    GameState snap = g.saveState();
    CHECK(snap.getBlocks().size() == 42);
    CHECK(snap.getPaddlePosition().x == Approx(150.f));

    Game g2;
    snap.apply(g2.getPaletka(), g2.getPilka(), g2.getBloki());

    CHECK(g2.getPaletka().getX() == Approx(150.f));
    CHECK(g2.getPilka().getX() == Approx(200.f));
    CHECK(g2.getPilka().getVx() == Approx(-3.f));
    CHECK(g2.getBloki().size() == 42);
    CHECK(g2.getBloki().front().getHP() == 2);
}