// CharacterSprite.hpp
#pragma once
#include "utils/Focusable.hpp"
#include "utils/VisualComponent.hpp"
#include <SFML/Graphics.hpp>
#include <functional>

class CharacterSprite : public Focusable, public VisualComponent
{
public:
    CharacterSprite(sf::RenderWindow &window,
                    sf::Font &font,
                    const std::string &texturePath,
                    sf::Vector2f position,
                    sf::Vector2f size);

    void setTexture(const std::string &path);
    void handleEvent(const sf::Event &e) override;
    void update() override;
    void draw() override;

    // Focusable interface:
    void onFocus() override;
    void onBlur() override;
    void onHover() override;
    void onClick() override;

    void setOnClick(std::function<void()> cb) { onClickCallback = std::move(cb); }

private:
    void resetVisual();

    sf::Texture texture;
    sf::Sprite sprite;
    sf::Vector2f baseSpriteScale;
    std::function<void()> onClickCallback;
};
