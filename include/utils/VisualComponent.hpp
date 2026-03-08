#pragma once
#include "Component.hpp"
#include <SFML/Graphics.hpp>

class VisualComponent : public virtual Component
{
public:
    VisualComponent(sf::RenderWindow &window,
                    sf::Font &font,
                    sf::Vector2f position,
                    sf::Vector2f size,
                    sf::Color baseColor)
        : Component(window, font),
          originalPosition(position),
          originalSize(size),
          baseColor(baseColor)
    {
        shape.setPosition(position);
        shape.setSize(size);
        shape.setFillColor(baseColor);
    }

    virtual ~VisualComponent() = default;

    virtual void setPosition(sf::Vector2f position)
    {
        originalPosition = position;
        shape.setPosition(position);
    }

    virtual void setSize(sf::Vector2f size)
    {
        originalSize = size;
        shape.setSize(size);
    }

    sf::Vector2f getPosition() const
    {
        return shape.getPosition();
    }

    sf::Vector2f getSize() const
    {
        return shape.getSize();
    }

    sf::FloatRect getBounds() const
    {
        return shape.getGlobalBounds();
    }

    bool isMouseOver() const
    {
        auto mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);
        return shape.getGlobalBounds().contains(worldPos);
    }

protected:
    sf::RectangleShape shape;
    sf::Vector2f originalPosition;
    sf::Vector2f originalSize;
    sf::Color baseColor;
};
