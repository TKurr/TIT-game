#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/Toggle.hpp"
#include "components/InputBox.hpp"
#include "components/TextBox.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"

class CreatePage : public Page
{
public:
    CreatePage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath);
    void setSelected(Focusable *newSelected);

private:
    Button createButton;
    Button backButton;
    Toggle fighter;
    Toggle mage;
    Toggle assassin;
    Toggle necromancer;
    Toggle berserker;
    TextBox label;
    InputBox name;
    Focusable *selectedClass;
};
