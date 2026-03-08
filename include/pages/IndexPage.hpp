#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"
#include "components/TextBox.hpp"

class IndexPage : public Page
{
public:
    IndexPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);
    void onEnter() override;

private:
    Button newGame;
    Button loadGame;
    TextBox title;
    TextBox shopOverlay;
};