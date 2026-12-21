#ifndef MENU_H
#define MENU_H
#include <SFML/Graphics.hpp>
#include <vector>

class Menu{
    private:
    sf::Font m_font;                 
    std::vector<sf::Text> m_items;
    std::size_t m_selected = 0;
    void refreshColors();

    public:
    Menu(float width, float height);
    Menu(const Menu&) = delete;      
    Menu& operator=(const Menu&) = delete;

    void moveUp();
    void moveDown();
    int getSelectedItem() const { return static_cast<int>(m_selected); }
    void draw(sf::RenderTarget& target) const;
    static constexpr int MAX_LICZBA_POZIOMOW = 3;
};
#endif