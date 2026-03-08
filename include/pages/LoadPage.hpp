#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"

class LoadPage : public Page
{
public:
    LoadPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);

private:
    Button backButton;
};