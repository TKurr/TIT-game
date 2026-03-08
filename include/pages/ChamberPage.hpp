#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/TextBox.hpp"
#include "Database/Database.hpp"
#include "Dungeon/Dungeon.hpp"
#include "Dungeon/Chamber.hpp"
#include <memory>
#include <vector>
#include "PageManager.hpp"
#include "components/CharacterSprite.hpp"

class ChamberPage : public Page
{
public:
    ChamberPage(sf::RenderWindow &w,
                sf::Font &f,
                PageManager &pm,
                const std::string &bg);

    void onEnter() override;

private:
    Button logBox;
    std::vector<CharacterSprite *> mobSprites;
    CharacterSprite *playerSprite = nullptr;

    std::unordered_map<std::string, std::string> mobTextureMap;
    std::unordered_map<std::string, std::string> charTextureMap;

    Dialog dialogQueue = {};

    void initMobTextureMap();
    void initCharTextureMap();
};
