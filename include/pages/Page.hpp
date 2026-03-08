#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class Focusable;
class PageManager;
class Component;

class Page
{
public:
    virtual ~Page() = default;

    virtual void handleEvent(const sf::Event &e);
    virtual void update();
    virtual void draw();

    virtual void onEnter() {};

    void onExit() { clearFocus(); }

    void setFocus(Focusable *f);
    Focusable *getFocus() const;
    void registerComponent(Component *f);
    void deregisterComponent(Component *component);
    void clearFocus();

    template <typename T>
    void addComponent(T *component)
    {
        component->setPage(this);
        registerComponent(component);
    }

    template <typename T>
    void removeComponent(T *component)
    {
        deregisterComponent(component);
    }

protected:
    Page(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);

    sf::RenderWindow &window;
    sf::Font &font;
    PageManager &pageManager;

    Focusable *focusedComponent = nullptr;
    std::vector<Component *> components;

    sf::Texture bgTexture;
    sf::Sprite bgSprite;
};