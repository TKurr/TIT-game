// CharacterSprite.cpp
#include "components/CharacterSprite.hpp"
#include "pages/Page.hpp"
#include <iostream>

CharacterSprite::CharacterSprite(sf::RenderWindow &window,
                                 sf::Font &font,
                                 const std::string &texturePath,
                                 sf::Vector2f position,
                                 sf::Vector2f size)
    : Component(window, font),
      VisualComponent(window, font, position, size, sf::Color::Transparent)
{
    setTexture(texturePath);
    baseSpriteScale = sprite.getScale();
    shape.setOutlineThickness(0.f);
    shape.setOutlineColor(sf::Color::Transparent);
}

void CharacterSprite::setTexture(const std::string &path)
{
    if (!texture.loadFromFile(path))
    {
        std::cerr << "texture not found: " << path << "\n";
        return;
    }
    sprite.setTexture(texture);
    auto texSize = sf::Vector2f(texture.getSize());
    sf::Vector2f scale(shape.getSize().x / texSize.x,
                       shape.getSize().y / texSize.y);
    sprite.setScale(scale);
    sprite.setPosition(originalPosition);
    baseSpriteScale = scale;
}

void CharacterSprite::onHover()
{
    // only if not focused:

    sprite.setScale(baseSpriteScale * 1.05f);
    sprite.setPosition(
        originalPosition -
        (sprite.getGlobalBounds().getSize() - shape.getSize()) * 0.5f);
    // shape.setOutlineColor(sf::Color(255, 255, 255, 180));
    // shape.setOutlineThickness(2.f);
}

void CharacterSprite::onFocus()
{
    focused = true;
}

void CharacterSprite::onBlur()
{
    focused = false;
}

void CharacterSprite::onClick()
{
    if (onClickCallback)
        onClickCallback();
    focused = true;
}

void CharacterSprite::resetVisual()
{
    // clear outline

    // reset sprite to base
    sprite.setScale(baseSpriteScale);
    sprite.setPosition(originalPosition);
}

void CharacterSprite::handleEvent(const sf::Event &e)
{
    if (e.type == sf::Event::MouseButtonPressed &&
        e.mouseButton.button == sf::Mouse::Left)
    {
        if (isMouseOver())
        {
            if (page)
                page->setFocus(this);
            onClick();
        }
        else if (page && page->getFocus() == this)
        {
            page->clearFocus();
        }
    }
}

void CharacterSprite::update()
{
    bool over = isMouseOver();
    bool focus = page && page->getFocus() == this;

    if (focused)
    {
        sprite.setColor(sf::Color(255, 255, 255, 255)); // fully lit (no dimming)
    }
    else
    {
        sprite.setColor(sf::Color(220, 220, 220, 255)); // default slightly dim
    }

    if (over)
    {
        onHover();
        if (focus && !focused)
            onFocus();
        else if (!focus && focused)
            onBlur();
    }
    else
    {
        resetVisual();
        // if (focused)
        //     onBlur();
    }
}

void CharacterSprite::draw()
{
    window.draw(shape);
    window.draw(sprite);
}
