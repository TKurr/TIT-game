#include "components/InputBox.hpp"
#include "pages/Page.hpp"

InputBox::InputBox(sf::RenderWindow &window,
                   sf::Font &font,
                   sf::Vector2f position,
                   sf::Vector2f size,
                   sf::Color color)
    : Component(window, font), VisualComponent(window, font, position, size, color)
{
    shape.setSize(size);
    shape.setFillColor(baseColor);
    shape.setPosition(position);
    shape.setOutlineThickness(0.f);

    text.setFont(font);
    text.setCharacterSize(18);
    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;
    if (brightness > 127)
        text.setFillColor(sf::Color::Black);
    else
        text.setFillColor(sf::Color::White);
    text.setPosition(position + sf::Vector2f{5.f, 5.f});
}

void InputBox::draw()
{
    window.draw(shape);
    window.draw(text);
}

void InputBox::update()
{
    if (page && page->getFocus() != this)
    {
        return;
    }
}

void InputBox::handleEvent(const sf::Event &e)
{
    if (e.type == sf::Event::MouseButtonPressed &&
        e.mouseButton.button == sf::Mouse::Left)
    {
        if (isMouseOver())
        {
            if (page)
            {
                page->setFocus(this);
            }
        }
        else if (page && page->getFocus() == this)
        {
            page->clearFocus();
        }
    }

    if (page && page->getFocus() == this && e.type == sf::Event::TextEntered)
    {
        if (e.text.unicode == 8 && !input.empty())
        {
            input.pop_back();
        }
        else if (e.text.unicode >= 32 && e.text.unicode < 128)
        {
            std::string tempInput = input + static_cast<char>(e.text.unicode);
            text.setString(tempInput);

            float textWidth = text.getLocalBounds().width;

            float maxWidth = shape.getSize().x - 10.f;

            if (textWidth <= maxWidth)
            {
                input += static_cast<char>(e.text.unicode);
                text.setString(input);
            }
            else
            {
            }
        }

        text.setString(input);
    }
}

void InputBox::onFocus()
{
    focused = true;
    auto clamp = [](int val)
    { return std::max(0, std::min(255, val)); };

    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;

    sf::Color focusOutlineColor;
    if (brightness < 101)
    {
        focusOutlineColor = sf::Color(
            clamp(baseColor.r + 100),
            clamp(baseColor.g + 100),
            clamp(baseColor.b + 100),
            baseColor.a);
    }
    else
    {
        focusOutlineColor = sf::Color(
            clamp(baseColor.r - 100),
            clamp(baseColor.g - 100),
            clamp(baseColor.b - 100),
            baseColor.a);
    }

    shape.setOutlineColor(focusOutlineColor);
    shape.setOutlineThickness(2.f);

    if (onFocusCallback)
        onFocusCallback();
}

void InputBox::onBlur()
{
    focused = false;
    shape.setOutlineColor(sf::Color::Transparent);
    shape.setOutlineThickness(0.f);

    if (onBlurCallback)
        onBlurCallback();
}

sf::FloatRect InputBox::getBounds() const
{
    return shape.getGlobalBounds();
}

bool InputBox::isMouseOver() const
{
    sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));
    return shape.getGlobalBounds().contains(mousePos);
}

void InputBox::setOnFocus(std::function<void()> callback)
{
    onFocusCallback = std::move(callback);
}

void InputBox::setOnBlur(std::function<void()> callback)
{
    onBlurCallback = std::move(callback);
}

std::string InputBox::getText()
{
    return text.getString().toAnsiString();
}

void InputBox::resetText()
{
    text.setString("");
}
