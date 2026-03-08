#pragma once
#include <SFML/Graphics.hpp>

class Page;

class Component
{
public:
    Component(sf::RenderWindow &window, sf::Font &font)
        : window(window), font(font), page(nullptr) {}

    virtual ~Component() = default;

    void setPage(Page *page) { this->page = page; }

    virtual void handleEvent(const sf::Event &e) = 0;
    virtual void update() = 0;
    virtual void draw() = 0;

protected:
    Page *page;
    sf::RenderWindow &window;
    sf::Font &font;
};
