#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "utils/Focusable.hpp"
#include "utils/VisualComponent.hpp"
#include "utils/Component.hpp"
#include <sstream>
#include <functional>

class Button : public Focusable, public VisualComponent
{
public:
    Button(sf::RenderWindow &window,
           sf::Font &font,
           const std::string &text,
           sf::Vector2f position,
           sf::Vector2f size,
           sf::Color color);
    Button(const Button &) = delete;
    Button &operator=(const Button &) = delete;

    void onFocus();
    void onBlur();
    void onHover();
    void onClick();

    void wrapLabel();

    void setOnFocus(std::function<void()> callback);
    void setOnBlur(std::function<void()> callback);
    void setOnHover(std::function<void()> callback);
    void setOnClick(std::function<void()> callback);

    void setText(std::string text);

    sf::FloatRect getBounds() const;
    bool isMouseOver() const;

    void handleEvent(const sf::Event &e) override;
    void update() override;
    void draw() override;
    virtual void resetShape();
    std::string getText() const
    {
        return label.getString();
    }

protected:
    sf::Text label;

    std::function<void()> onFocusCallback = nullptr;
    std::function<void()> onBlurCallback = nullptr;
    std::function<void()> onHoverCallback = nullptr;
    std::function<void()> onClickCallback = nullptr;

    float padding = 10.f;
};