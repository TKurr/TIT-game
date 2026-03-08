#include "pages/Page.hpp"
#include "utils/Focusable.hpp"
#include "utils/Component.hpp"

Page::Page(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : window(window), font(font), pageManager(pageManager)
{
    if (!bgTexture.loadFromFile(bgPath))
    {
        return;
    }

    bgSprite.setTexture(bgTexture);

    float scaleX = static_cast<float>(window.getSize().x) / bgTexture.getSize().x;
    float scaleY = static_cast<float>(window.getSize().y) / bgTexture.getSize().y;
    float scale = std::max(scaleX, scaleY);
    bgSprite.setScale(scale, scale);
    sf::FloatRect temp = bgSprite.getGlobalBounds();
    bgSprite.setPosition((window.getSize().x - temp.width), (window.getSize().y - temp.height));
}

void Page::setFocus(Focusable *f)
{
    if (focusedComponent == f)
        return;
    if (focusedComponent)
        focusedComponent->onBlur();
    focusedComponent = f;
    if (focusedComponent)
        focusedComponent->onFocus();
}

Focusable *Page::getFocus() const
{
    return focusedComponent;
}

void Page::registerComponent(Component *f)
{
    components.push_back(f);
}

void Page::clearFocus()
{
    if (focusedComponent)
    {
        focusedComponent->onBlur();
        focusedComponent = nullptr;
    }
}

void Page::handleEvent(const sf::Event &e)
{
    for (auto *c : components)
        c->handleEvent(e);
}

void Page::update()
{
    for (auto *c : components)
        c->update();
}

void Page::draw()
{
    window.draw(bgSprite);
    for (auto *c : components)
        c->draw();
}

void Page::deregisterComponent(Component *component)
{
    auto it = std::find(components.begin(), components.end(), component);
    if (it != components.end())
    {
        components.erase(it);
    }
}