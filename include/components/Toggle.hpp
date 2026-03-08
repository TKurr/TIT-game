#pragma once

#include "components/Button.hpp"
#include <iostream>

class Toggle : public Button
{
public:
    Toggle(sf::RenderWindow &window,
           sf::Font &font,
           const std::string &text,
           sf::Vector2f position,
           sf::Vector2f size,
           int charSize,
           sf::Color baseColour);

    Toggle(const Toggle &) = delete;
    Toggle &operator=(const Toggle &) = delete;

    bool isSelected() const { return selected; }
    void setSelected(bool boolean);
    void onClick() override;
    void resetShape() override;
    void onHover() override;
    void update() override;

    bool getSelected();
    sf::Color getSelectedFill(sf::Color color, bool brighten);
    void setCharacterSize(unsigned int size);

private:
    bool selected = false;
    unsigned int characterSize = 18;
    void applyHighlight();
    void applyHighlight(sf::Color color, bool positive);
};