#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/TextBox.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"

class DungeonPage : public Page
{
public:
    DungeonPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);

private:
    Button backButton;
    TextBox dungeonTitle;
    Button rankEButton;
    Button rankDButton;
    Button rankCButton;
    Button rankBButton;
    Button rankAButton;
    Button rankSButton;
    Button specialButton;
    TextBox dungeonOverlay;
};
