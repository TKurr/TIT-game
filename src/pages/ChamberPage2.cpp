// pages/ChamberPage2.cpp
#include "pages/ChamberPage2.hpp"
#include <iostream>

ChamberPage2::ChamberPage2(sf::RenderWindow &w,
                           sf::Font &f,
                           PageManager &pm,
                           const std::string &bg)
    : Page(w, f, pm, bg),
      logBox(w, f, "", {220, 420}, {560, 160}, 14, sf::Color(0, 0, 0, 170), sf::Color::White, false),
      infoBox(w, f, "", {220, 420}, {420, 160}, 14, sf::Color(0, 0, 0, 0), sf::Color::White, false),
      chooseAction(w, f, "Choose Action",
                   {220 + 560 - 130, 420 + 160 - 50},
                   {120, 40},
                   sf::Color(50, 150, 250, 220)),
      executeAction(w, f, "Execute Action",
                    {220 + 560 - 130, 420 - 50},
                    {120, 40},
                    sf::Color(50, 150, 250, 220))
{
    initMobTextureMap();
    initCharTextureMap();
    chooseAction.setOnClick([this]()
                            { this->pageManager.switchTo(11); });
    executeAction.setOnClick([this]()
                             {  auto *session = pageManager.getSessionManager().getCurrentSession();
                                if (!session) return;
                            
                                auto *dungeon = session->getCurrentDungeon();
                                if (!dungeon) return;
                            
                                auto *chamber = dungeon->getCurrentChamber();
                                if (!chamber) return;
                            
                                auto *turn = chamber->getCurrentTurn().get();
                                if (!turn) return;

                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                dungeon->update(*session);
                                this->pageManager.switchTo(9); });
}

void ChamberPage2::initMobTextureMap()
{
    mobTextureMap = {
        {"Orc", "data/assets/entities/orc.png"},
        {"Goblin", "data/assets/entities/goblin.png"},
        {"Slime", "data/assets/entities/slime.png"},
        {"Skeleton", "data/assets/entities/skeleton.png"},
        {"Ogre", "data/assets/entities/ogre.png"},
        {"Dark_Knight", "data/assets/entities/dark_knight.png"},
        {"Demon_Lord", "data/assets/entities/demon_lord.png"},
        {"Lich", "data/assets/entities/lich.png"}};
}

void ChamberPage2::initCharTextureMap()
{
    charTextureMap = {
        {"Assassin", "data/assets/entities/assassin-backward.png"},
        {"Berserker", "data/assets/entities/berserker-backward.png"},
        {"Fighter", "data/assets/entities/fighter-backward.png"},
        {"Mage", "data/assets/entities/mage-backward.png"},
        {"Necromancer", "data/assets/entities/necromancer-backward.png"}};
}

#include <iostream>

void ChamberPage2::onEnter()
{
    std::cout << "[DEBUG] ChamberPage2::onEnter()\n";

    removeComponent(&logBox);
    removeComponent(&infoBox);
    removeComponent(&chooseAction);
    removeComponent(&executeAction);

    // --- tear down old sprites ---
    if (playerSprite)
    {
        std::cout << "[DEBUG] Removing old player sprite.\n";
        removeComponent(playerSprite);
        delete playerSprite;
        playerSprite = nullptr;
    }
    for (auto *s : mobSprites)
    {
        std::cout << "[DEBUG] Removing old mob sprite.\n";
        removeComponent(s);
        delete s;
    }
    mobSprites.clear();

    // --- spawn player sprite ---
    auto *session = pageManager.getSessionManager().getCurrentSession();
    if (session)
    {
        auto *player = session->getCharacter();
        if (player)
        {
            std::string key = player->getType();
            std::cout << "[DEBUG] Player type: " << key << "\n";
            auto it = charTextureMap.find(key);
            const std::string &path = it != charTextureMap.end()
                                          ? it->second
                                          : "data/assets/entities/fighter-backward.png";
            std::cout << "[DEBUG] Player sprite path: " << path << "\n";

            playerSprite = new CharacterSprite(
                window, font, path,
                {0.f, 300.f},
                {200.f, 300.f});
            addComponent(playerSprite);
            std::cout << "[DEBUG] Player sprite added.\n";
        }
        else
        {
            std::cout << "[WARN] Player not found in session.\n";
        }
    }
    else
    {
        std::cout << "[WARN] No active session found.\n";
    }

    // --- spawn mob sprites ---
    if (!session)
    {
        std::cout << "[ERROR] Aborting: session is null.\n";
        return;
    }

    auto *dungeon = session->getCurrentDungeon();
    if (!dungeon)
    {
        std::cout << "[ERROR] Aborting: dungeon is null.\n";
        return;
    }

    auto *chamber = dungeon->getCurrentChamber();
    if (!chamber)
    {
        std::cout << "[ERROR] Aborting: chamber is null.\n";
        return;
    }

    const auto &mobs = chamber->getMobs();
    std::cout << "[DEBUG] Spawning " << mobs.size() << " mob sprites.\n";

    float startX = 200.f, y = 250.f, spacing = 100.f;
    sf::Vector2f sz{100.f, 150.f};

    for (size_t i = 0; i < mobs.size(); ++i)
    {
        Unit *mob = mobs[i];
        std::string type = mob->getType();
        auto it = mobTextureMap.find(type);
        const std::string &path = it != mobTextureMap.end()
                                      ? it->second
                                      : "data/assets/entities/default.png";
        std::cout << "[DEBUG] Mob #" << i << " Type: " << type << ", Texture: " << path << "\n";

        auto *spr = new CharacterSprite(
            window, font, path,
            {startX + i * spacing, y},
            sz);
        addComponent(spr);
        mobSprites.push_back(spr);
    }

    auto turnUP = chamber->getCurrentTurn().get();
    if (!turnUP)
    {
        std::cout << "[WARN] No current turn available.\n";
        return;
    }

    auto *action = turnUP->getAction();
    std::string actionType = action ? action->getActionType() : "Not chosen";
    std::string used = action ? action->getUsedItemName() : "";

    std::string line1 = "Action: " + actionType + (used.empty() ? "" : " (" + used + ")");
    std::cout << "[DEBUG] Current Turn - " << line1 << "\n";

    auto targets = turnUP->getTargets();
    std::string targetStr = "Not chosen";
    if (!targets.empty())
    {
        targetStr.clear();
        for (auto *u : targets)
        {
            if (!targetStr.empty())
                targetStr += ", ";
            targetStr += u->getName();
        }
    }
    std::string line2 = "Target: " + targetStr;
    std::cout << "[DEBUG] Current Turn - " << line2 << "\n";

    infoBox.setText(line1 + "\n" + line2);

    addComponent(&logBox);
    addComponent(&infoBox);
    addComponent(&chooseAction);
    addComponent(&executeAction);

    std::cout
        << "[DEBUG] Components added: logBox, infoBox, chooseAction.\n";
}
