#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/InputBox.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"

class PausePage : public Page
{
public:
    PausePage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);

private:
    Button exitButton;
    Button saveButton;
    InputBox saveName;
    Button backButton;
};
