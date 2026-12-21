cmake_minimum_required(VERSION 3.24)
project(Arkanoid LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Statyczne biblioteki: dzieki temu nie trzeba kopiowac DLL obok pliku .exe
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# SFML: tylko to, co jest potrzebne (mniej zaleznosci do pobrania i zbudowania)
set(SFML_BUILD_AUDIO   OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)  # SFML 3.1: bez Mbed TLS i libssh2
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC      OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    SYSTEM)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.16.1
    GIT_SHALLOW ON
    SYSTEM)
FetchContent_MakeAvailable(SFML Catch2)

# Potrzebne do catch_discover_tests() przy pobraniu Catch2 przez FetchContent
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)

add_library(arkanoid_core STATIC
    game.cpp GameState.cpp paletka.cpp pilka.cpp stone.cpp)
target_include_directories(arkanoid_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(arkanoid_core PUBLIC SFML::Graphics SFML::Window SFML::System)

add_executable(arkanoid main.cpp menu.cpp)
target_link_libraries(arkanoid PRIVATE arkanoid_core)

enable_testing()
add_executable(unit_tests
    tests/test_paletka.cpp
    tests/test_pilka.cpp
    tests/test_stone.cpp
    tests/test_gamestate.cpp
    tests/test_game.cpp)
target_link_libraries(unit_tests PRIVATE arkanoid_core Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(unit_tests)