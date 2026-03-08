// pages/ChamberPage2.hpp
#pragma once

#include "Page.hpp"
#include "components/TextBox.hpp"
#include "components/Button.hpp"
#include "components/CharacterSprite.hpp"
#include "Dungeon/Chamber.hpp"
#include "PageManager.hpp"

#include <vector>
#include <unordered_map>
#include <string>

class ChamberPage2 : public Page
{
public:
    ChamberPage2(sf::RenderWindow &w,
                 sf::Font &f,
                 PageManager &pm,
                 const std::string &bg);

    void onEnter() override;

private:
    TextBox logBox;
    TextBox infoBox;
    Button chooseAction;
    Button executeAction;

    CharacterSprite *playerSprite = nullptr;
    std::vector<CharacterSprite *> mobSprites;

    std::unordered_map<std::string, std::string> mobTextureMap;
    std::unordered_map<std::string, std::string> charTextureMap;

    // our three actions:
    std::vector<std::string> actions = {"Attack", "Skill", "Potion"};
    size_t actionIndex = 0;

    void initMobTextureMap();
    void initCharTextureMap();
};
