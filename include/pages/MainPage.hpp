#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/Toggle.hpp"
#include "components/InputBox.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"

class MainPage : public Page
{
public:
    MainPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);

private:
    Button pauseButton;
    Button shopButton;
    Button dungeonButton;
    Button profileButton;
};
