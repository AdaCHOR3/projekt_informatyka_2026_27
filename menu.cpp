#include "menu.hpp"
#include <stdexcept>

Menu::Menu(float width, float height)
{
    if (!m_font.openFromFile("assets/arial.ttf"))
        throw std::runtime_error("Cannot load font");

    const char *names[] = {"Nowa gra", "Wczytaj gre", "Wyniki", "Wyjście"};
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++)
    {
    sf::Text t(m_font, names[i], 36);
    t.setPosition({width / 2.f - 80.f, height / 2.f - 60.f + i * 60.f});
    m_items.push_back(t);
    }
    refreshColors();
}

void Menu::refreshColors()
{
    for (std::size_t i = 0; i < m_items.size(); i++)
    {
        if (i == m_selected)
            m_items[i].setFillColor(sf::Color::Red);
        else
            m_items[i].setFillColor(sf::Color::White);
    }
}

void Menu::moveUp()
{
    if (m_selected > 0)
        m_selected = m_selected - 1;
    refreshColors();
}

void Menu::moveDown()
{
    if (m_selected + 1 < m_items.size())
        m_selected = m_selected + 1;
    refreshColors();
}

void Menu::draw(sf::RenderTarget &target) const
{
    for (const auto &t : m_items)
        target.draw(t);
}
