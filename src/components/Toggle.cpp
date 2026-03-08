#include "components/Toggle.hpp"
#include "pages/Page.hpp"

Toggle::Toggle(sf::RenderWindow &window,
               sf::Font &font,
               const std::string &text,
               sf::Vector2f position,
               sf::Vector2f size,
               int charSize,
               sf::Color baseColour)
    : Component(window, font), Button(window, font, text, position, size, baseColour), characterSize(charSize)
{
    label.setCharacterSize(characterSize);
}

void Toggle::applyHighlight()
{
    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;
    bool brighten = brightness < 128;

    shape.setFillColor(getSelectedFill(baseColor, brighten));
}

void Toggle::applyHighlight(sf::Color color, bool brighten)
{
    shape.setFillColor(getSelectedFill(color, brighten));
}

sf::Color Toggle::getSelectedFill(sf::Color color, bool brighten)
{
    auto clamp = [](int val)
    { return std::clamp(val, 0, 255); };

    if (selected)
    {
        int delta = brighten ? 50 : -50;
        color.r = clamp(color.r + delta);
        color.g = clamp(color.g + delta);
        color.b = clamp(color.b + delta);
    }

    return color;
}

void Toggle::onClick()
{
    selected = !selected;
    Button::onClick();
}

void Toggle::onHover()
{
    sf::Color hoverColor = baseColor;
    auto clamp = [](int val)
    { return std::clamp(val, 0, 255); };

    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;
    int delta = brightness < 101 ? 30 : -30;

    hoverColor.r = clamp(hoverColor.r + delta);
    hoverColor.g = clamp(hoverColor.g + delta);
    hoverColor.b = clamp(hoverColor.b + delta);

    applyHighlight(hoverColor, delta > 0);
}

bool Toggle::getSelected()
{
    return selected;
}

void Toggle::update()
{
    if (isMouseOver())
    {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && focused)
        {
            shape.setSize(originalSize);
            shape.setPosition(originalPosition);
            label.setCharacterSize(characterSize);
            sf::FloatRect textBounds = label.getLocalBounds();
            label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
            label.setPosition(originalPosition + originalSize / 2.f);

            int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;
            sf::Color clickColor = baseColor;
            int delta = brightness < 101 ? 60 : -60;

            clickColor.r = std::clamp(clickColor.r + delta, 0, 255);
            clickColor.g = std::clamp(clickColor.g + delta, 0, 255);
            clickColor.b = std::clamp(clickColor.b + delta, 0, 255);

            applyHighlight(clickColor, delta > 0);
        }
        else
        {
            onHover();
        }
    }
    else
    {
        resetShape();
    }

    bool currentlyFocused = (page && page->getFocus() == this);
    if (currentlyFocused && !focused)
        onFocus();
    else if (!currentlyFocused && focused)
        onBlur();
}

void Toggle::setCharacterSize(unsigned int size)
{
    label.setCharacterSize(size);
}

void Toggle::resetShape()
{
    shape.setSize(originalSize);
    shape.setPosition(originalPosition);
    applyHighlight();

    shape.setOutlineThickness(focused ? 2.f : 0.f);
    shape.setOutlineColor(focused ? shape.getOutlineColor() : sf::Color::Transparent);

    label.setCharacterSize(characterSize);
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    label.setPosition(originalPosition + originalSize / 2.f);
}

void Toggle::setSelected(bool boolean)
{
    selected = boolean;
}