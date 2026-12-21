#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "GameState.hpp"

using Catch::Approx;
namespace fs = std::filesystem;

namespace {

struct TempFile {
    std::string path;
    explicit TempFile(const std::string& name)
        : path((fs::temp_directory_path() / name).string()) {
        fs::remove(path);
    }
    ~TempFile() { fs::remove(path); }
    void write(const std::string& content) const {
        std::ofstream f(path);
        f << content;
    }
};

std::vector<Stone> sampleStones() {
    std::vector<Stone> v;
    v.emplace_back(sf::Vector2f{0.f, 50.f}, sf::Vector2f{Stone::SZEROKOSC, Stone::WYSOKOSC}, 3);
    v.emplace_back(sf::Vector2f{107.f, 50.f}, sf::Vector2f{Stone::SZEROKOSC, Stone::WYSOKOSC}, 2);
    v.emplace_back(sf::Vector2f{214.f, 77.f}, sf::Vector2f{Stone::SZEROKOSC, Stone::WYSOKOSC}, 1);
    return v;
}

}

TEST_CASE("GameState::capture zapisuje stan obiektow", "[gamestate]") {
    Paletka paddle(111.f, 440.f);
    Pilka ball(50.f, 60.f, -2.f, 5.f);
    auto stones = sampleStones();

    GameState s;
    s.capture(paddle, ball, stones);

    CHECK(s.getPaddlePosition().x == Approx(111.f));
    CHECK(s.getPaddlePosition().y == Approx(440.f));
    CHECK(s.getBallPosition().x == Approx(50.f));
    CHECK(s.getBallPosition().y == Approx(60.f));
    CHECK(s.getBallVelocity().x == Approx(-2.f));
    CHECK(s.getBallVelocity().y == Approx(5.f));

    REQUIRE(s.getBlocks().size() == 3);
    CHECK(s.getBlocks()[1].x == Approx(107.f));
    CHECK(s.getBlocks()[1].y == Approx(50.f));
    CHECK(s.getBlocks()[1].hp == 2);
    CHECK(s.getBlocks()[2].hp == 1);
}

TEST_CASE("GameState::capture nadpisuje poprzednie bloki", "[gamestate]") {
    Paletka paddle;
    Pilka ball;
    auto stones = sampleStones();

    GameState s;
    s.capture(paddle, ball, stones);
    REQUIRE(s.getBlocks().size() == 3);

    stones.pop_back();
    s.capture(paddle, ball, stones);
    CHECK(s.getBlocks().size() == 2);
}

TEST_CASE("GameState::apply odtwarza stan", "[gamestate]") {
    Paletka paddle(111.f, 440.f);
    Pilka ball(50.f, 60.f, -2.f, 5.f);
    auto stones = sampleStones();

    GameState s;
    s.capture(paddle, ball, stones);

    Paletka paddle2;
    Pilka ball2;
    std::vector<Stone> stones2;
    stones2.emplace_back(sf::Vector2f{1.f, 1.f}, sf::Vector2f{10.f, 10.f}, 3);  // zostanie wyczyszczony

    s.apply(paddle2, ball2, stones2);

    CHECK(paddle2.getX() == Approx(111.f));
    CHECK(ball2.getX() == Approx(50.f));
    CHECK(ball2.getY() == Approx(60.f));
    CHECK(ball2.getVx() == Approx(-2.f));
    CHECK(ball2.getVy() == Approx(5.f));

    REQUIRE(stones2.size() == 3);
    CHECK(stones2[0].getHP() == 3);
    CHECK(stones2[1].getHP() == 2);
    CHECK(stones2[2].getHP() == 1);
    CHECK(stones2[1].getPosition().x == Approx(107.f));
    CHECK(stones2[2].getPosition().y == Approx(77.f));
    CHECK(stones2[0].getSize().x == Approx(Stone::SZEROKOSC));
}

TEST_CASE("GameState: zapis i odczyt z pliku (round-trip)", "[gamestate][plik]") {
    TempFile tmp("arkanoid_test_roundtrip.txt");

    Paletka paddle(111.5f, 440.f);
    Pilka ball(50.25f, 60.5f, -2.f, 5.f);
    auto stones = sampleStones();

    GameState original;
    original.capture(paddle, ball, stones);
    REQUIRE(original.saveToFile(tmp.path));

    GameState loaded;
    REQUIRE(loaded.loadFromFile(tmp.path));

    CHECK(loaded.getPaddlePosition().x == Approx(111.5f));
    CHECK(loaded.getPaddlePosition().y == Approx(440.f));
    CHECK(loaded.getBallPosition().x == Approx(50.25f));
    CHECK(loaded.getBallPosition().y == Approx(60.5f));
    CHECK(loaded.getBallVelocity().x == Approx(-2.f));
    CHECK(loaded.getBallVelocity().y == Approx(5.f));

    REQUIRE(loaded.getBlocks().size() == 3);
    for (std::size_t i = 0; i < 3; ++i) {
        CHECK(loaded.getBlocks()[i].x == Approx(original.getBlocks()[i].x));
        CHECK(loaded.getBlocks()[i].y == Approx(original.getBlocks()[i].y));
        CHECK(loaded.getBlocks()[i].hp == original.getBlocks()[i].hp);
    }
}

TEST_CASE("GameState: zapis pustej listy blokow", "[gamestate][plik]") {
    TempFile tmp("arkanoid_test_empty.txt");
    GameState s;
    s.capture(Paletka{}, Pilka{}, std::vector<Stone>{});
    REQUIRE(s.saveToFile(tmp.path));

    GameState loaded;
    REQUIRE(loaded.loadFromFile(tmp.path));
    CHECK(loaded.getBlocks().empty());
}

TEST_CASE("GameState::loadFromFile - bledne dane", "[gamestate][plik]") {
    TempFile tmp("arkanoid_test_bad.txt");
    GameState s;

    SECTION("nieistniejacy plik") {
        CHECK_FALSE(s.loadFromFile((fs::temp_directory_path() / "arkanoid_nie_istnieje.txt").string()));
    }
    SECTION("pusty plik") {
        tmp.write("");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("zla etykieta PADDLE") {
        tmp.write("PADDLEX 1 2\nBALL 1 2 3 4\nBLOCKS_COUNT 0\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("zla etykieta BALL") {
        tmp.write("PADDLE 1 2\nPILKA 1 2 3 4\nBLOCKS_COUNT 0\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("zla etykieta BLOCKS_COUNT") {
        tmp.write("PADDLE 1 2\nBALL 1 2 3 4\nBLOKI 0\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("ujemna liczba blokow") {
        tmp.write("PADDLE 1 2\nBALL 1 2 3 4\nBLOCKS_COUNT -1\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("za malo blokow w pliku") {
        tmp.write("PADDLE 1 2\nBALL 1 2 3 4\nBLOCKS_COUNT 2\n0 0 1\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("hp = 0") {
        tmp.write("PADDLE 1 2\nBALL 1 2 3 4\nBLOCKS_COUNT 1\n0 0 0\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("hp > 3") {
        tmp.write("PADDLE 1 2\nBALL 1 2 3 4\nBLOCKS_COUNT 1\n0 0 4\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
    SECTION("nienumeryczne wartosci") {
        tmp.write("PADDLE abc def\nBALL 1 2 3 4\nBLOCKS_COUNT 0\n");
        CHECK_FALSE(s.loadFromFile(tmp.path));
    }
}

TEST_CASE("GameState::loadFromFile - nieudany odczyt nie psuje obecnego stanu", "[gamestate][plik]") {
    TempFile good("arkanoid_test_good.txt");
    TempFile bad("arkanoid_test_bad2.txt");

    GameState s;
    s.capture(Paletka(77.f, 440.f), Pilka(1.f, 2.f, 3.f, 4.f), sampleStones());
    REQUIRE(s.saveToFile(good.path));

    GameState target;
    REQUIRE(target.loadFromFile(good.path));

    bad.write("PADDLE 1 2\nBALL 1 2 3 4\nBLOCKS_COUNT 1\n0 0 99\n");
    CHECK_FALSE(target.loadFromFile(bad.path));

    CHECK(target.getPaddlePosition().x == Approx(77.f));
    CHECK(target.getBlocks().size() == 3);
}

TEST_CASE("GameState::saveToFile - niemozliwa sciezka", "[gamestate][plik]") {
    GameState s;
    s.capture(Paletka{}, Pilka{}, std::vector<Stone>{});
    auto badPath = (fs::temp_directory_path() / "arkanoid_brak_katalogu" / "x" / "save.txt").string();
    CHECK_FALSE(s.saveToFile(badPath));
}