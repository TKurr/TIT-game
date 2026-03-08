#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "utils/VisualComponent.hpp"
#include "utils/Component.hpp"

class TextBox : public VisualComponent
{
public:
    TextBox(sf::RenderWindow &window,
            sf::Font &font,
            const std::string &text,
            sf::Vector2f position,
            sf::Vector2f size,
            int charSize,
            sf::Color backgroundColor = sf::Color(220, 220, 220),
            sf::Color fillColor = sf::Color::Black,
            bool bold = true);

    void setText(const std::string &text);
    void setTextColor(const sf::Color &color);
    void setBackgroundColor(const sf::Color &color);
    void setFontSize(int size);

    void handleEvent(const sf::Event &e) override;
    void update() override;
    void draw() override;
    void setSize(sf::Vector2f size) override;
    void wrapText();

private:
    sf::Text displayedText;
    float padding = 10.f;
};
