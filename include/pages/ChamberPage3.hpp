// pages/ChamberPage3.hpp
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

enum class Tab
{
    Attack,
    Skill,
    Potion
};

class ChamberPage3 : public Page
{
public:
    ChamberPage3(sf::RenderWindow &w,
                 sf::Font &f,
                 PageManager &pm,
                 const std::string &bg);

    void onEnter() override;

private:
    TextBox logBox;
    TextBox selected;
    Button choose; // “Execute”

    Tab currentTab = Tab::Attack;

    Tab chosenAction = Tab::Attack;

    Button attackTab;
    Button skillTab;
    Button potionTab;
    // Action *chosenAction = nullptr;
    Skill *pickedSkill = nullptr;
    Potion *pickedPotion = nullptr;

    std::vector<Button *> skills;
    std::vector<Button *> potions;

    CharacterSprite *playerSprite = nullptr;
    std::vector<CharacterSprite *> mobSprites;

    std::unordered_map<std::string, std::string> mobTextureMap;
    std::unordered_map<std::string, std::string> charTextureMap;

    void initMobTextureMap();
    void initCharTextureMap();

    void refreshItemButtons();
};
