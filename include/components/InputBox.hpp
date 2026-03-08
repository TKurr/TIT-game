#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <functional>
#include "utils/Focusable.hpp"
#include "utils/VisualComponent.hpp"
#include "utils/Component.hpp"

class InputBox : public Focusable, public VisualComponent
{
public:
    InputBox(sf::RenderWindow &window,
             sf::Font &font,
             sf::Vector2f position,
             sf::Vector2f size,
             sf::Color color);
    InputBox(const InputBox &) = delete;
    InputBox &operator=(const InputBox &) = delete;

    void handleEvent(const sf::Event &e) override;
    void update() override;
    void draw() override;

    void onFocus() override;
    void onBlur() override;

    sf::FloatRect getBounds() const;
    bool isMouseOver() const;

    void setOnFocus(std::function<void()> callback);
    void setOnBlur(std::function<void()> callback);
    void resetText();

    std::string getText();

private:
    sf::Text text;
    std::string input;

    std::function<void()> onFocusCallback = nullptr;
    std::function<void()> onBlurCallback = nullptr;
};