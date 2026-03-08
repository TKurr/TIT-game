// pages/ChamberPage3.cpp
#include "pages/ChamberPage3.hpp"
#include <iostream>

ChamberPage3::ChamberPage3(sf::RenderWindow &w,
                           sf::Font &f,
                           PageManager &pm,
                           const std::string &bg)
    : Page(w, f, pm, bg),
      logBox(w, f, "", {220, 420}, {560, 160}, 14, sf::Color(0, 0, 0, 170), sf::Color::White, false),
      selected(w, f, "", {220 + 340, 420 - 50}, {230, 40}, 14, sf::Color::Black, sf::Color::White, false),
      choose(w, f, "Execute", {220 + 400, 420 + 100}, {100, 40}, sf::Color(200, 200, 80, 220)),
      attackTab(w, f, "Attack", {220 + 10, 420 - 50}, {100, 40}, sf::Color(80, 80, 200, 220)),
      skillTab(w, f, "Skill", {220 + 120, 420 - 50}, {100, 40}, sf::Color(80, 200, 80, 220)),
      potionTab(w, f, "Potion", {220 + 230, 420 - 50}, {100, 40}, sf::Color(200, 80, 80, 220))

{
    addComponent(&selected);

    initMobTextureMap();
    initCharTextureMap();

    attackTab.setOnClick([this]()
                         {
        currentTab = Tab::Attack;
        refreshItemButtons(); });
    skillTab.setOnClick([this]()
                        {
        currentTab = Tab::Skill;
        refreshItemButtons(); });
    potionTab.setOnClick([this]()
                         {
        currentTab = Tab::Potion;
        refreshItemButtons(); });

    choose.setOnClick([this]()
                      {
            auto *session = pageManager.getSessionManager().getCurrentSession();
            if (!session) return;
        
            auto *dungeon = session->getCurrentDungeon();
            if (!dungeon) return;
        
            auto *chamber = dungeon->getCurrentChamber();
            if (!chamber) return;
        
            auto *turn = chamber->getCurrentTurn().get();
            if (!turn) return;

            turn->setTarget({});
            if (chosenAction == Tab::Attack) {
                std::cout << "[DEBUG] Action: Attack\n";
                turn->chooseAttack();
            }
            else if (chosenAction == Tab::Potion) {
                if (!pickedPotion) {
                    std::cout << "[ERROR] pickedPotion is null!\n";
                } else {
                    std::cout << "[DEBUG] Action: Potion - " << pickedPotion->getName() << "\n";
                    turn->choosePotion(pickedPotion);
                    std::cout<<"choose potion success\n";
                }
            }
            else if (chosenAction == Tab::Skill && pickedSkill) {
                std::cout << "[DEBUG] Action: Skill - " << pickedSkill->getName() << "\n";
                turn->chooseSkill(*pickedSkill);
            }
            else {
                std::cout << "[WARN] No action selected.\n";
                return;
            }

            std::cout << "[DEBUG] Current TurnState: "
          << (turn->getState() == TurnState::Ready ? "Ready"
              : turn->getState() == TurnState::Pending ? "Pending"
              : "Unknown")
          << "\n";
        
            // Check if the turn is ready (i.e., target was auto-selected)
            if (turn->getState()==TurnState::Ready) {
                std::cout << "[DEBUG] Target(s) auto-selected. Proceeding to page 10.\n";
                pageManager.switchTo(10); // auto-target: go to page 10
            } else {
                std::cout << "[DEBUG] No target set. Proceeding to manual target page (12).\n";
                pageManager.switchTo(12); // manual target selection
            } });
}

void ChamberPage3::initMobTextureMap()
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

void ChamberPage3::initCharTextureMap()
{
    charTextureMap = {
        {"Assassin", "data/assets/entities/assassin-backward.png"},
        {"Berserker", "data/assets/entities/berserker-backward.png"},
        {"Fighter", "data/assets/entities/fighter-backward.png"},
        {"Mage", "data/assets/entities/mage-backward.png"},
        {"Necromancer", "data/assets/entities/necromancer-backward.png"}};
}

#include <iostream>

void ChamberPage3::onEnter()
{
    std::cout << "[DEBUG] ChamberPage3::onEnter()\n";

    removeComponent(&logBox);
    removeComponent(&logBox);
    removeComponent(&attackTab);
    removeComponent(&potionTab);
    removeComponent(&skillTab);
    removeComponent(&choose);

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

    for (auto *b : skills)
    {
        removeComponent(b);
        delete b;
    }
    skills.clear();

    for (auto *b : potions)
    {
        removeComponent(b);
        delete b;
    }
    potions.clear();

    currentTab = Tab::Attack;
    // chosenAction = nullptr;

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

    float startX = 200.f, spacing = 100.f;
    float y = 250.f;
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

    /* ------------------------------------------------------------------ */
    /*  Layout constants                                                  */
    /* ------------------------------------------------------------------ */
    startX = 220.f;       // left edge of the logBox
    float startY = 420.f; // top edge  of the logBox
    float buttonW = 160.f;
    float buttonH = 40.f;
    float pad = 8.f;
    float bottomY = 600.f - buttonH; // window bottom guard (600-40)

    /* ------------------------------------------------------------------ */
    /*  Make sure vectors are empty before repopulating                   */
    /* ------------------------------------------------------------------ */
    for (auto *b : skills)
    {
        removeComponent(b);
        delete b;
    }
    skills.clear();
    for (auto *b : potions)
    {
        removeComponent(b);
        delete b;
    }
    potions.clear();

    /* ------------------------------------------------------------------ */
    /*  Lay out  ➜  SKILL  buttons                                        */
    /* ------------------------------------------------------------------ */
    auto *player = session->getCharacter();
    float x = startX;
    y = startY;

    for (const Skill &skill : player->getSkills())
    {
        if (y > bottomY)
        {
            y = startY;
            x += buttonW + pad;
        }

        auto *b = new Button(window, font, skill.getName(),
                             {x, y}, {buttonW, buttonH},
                             sf::Color(80, 160, 250, 200));
        b->setOnClick([this, &skill]()
                      {
                          pickedSkill = const_cast<Skill *>(&skill);
                          pickedPotion = nullptr;
                          chosenAction = Tab::Skill;
                          selected.setText(skill.getName()); });
        addComponent(b);
        skills.push_back(b);
        y += buttonH + pad;
    }

    /* ------------------------------------------------------------------ */
    /*  Lay out  ➜  POTION  buttons                                       */
    /* ------------------------------------------------------------------ */
    x = startX; //  <-- reset column
    y = startY; //  <-- reset row

    for (Potion *potion : player->getBackpack().getPotions())
    {
        if (y > bottomY)
        {
            y = startY;
            x += buttonW + pad;
        }

        auto *b = new Button(window, font, potion->getName(),
                             {x, y}, {buttonW, buttonH},
                             sf::Color(250, 180, 80, 200));
        b->setOnClick([this, potion]()
                      {
                          pickedPotion = potion;
                          pickedSkill = nullptr;
                          chosenAction = Tab::Potion;
                          selected.setText(potion->getName()); });
        addComponent(b);
        potions.push_back(b);
        y += buttonH + pad;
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

    addComponent(&logBox);
    addComponent(&attackTab);
    addComponent(&potionTab);
    addComponent(&skillTab);
    addComponent(&choose);

    refreshItemButtons();

    std::cout << "[DEBUG] Components added: logBox, infoBox, chooseAction.\n";
}

void ChamberPage3::refreshItemButtons()
{
    for (auto *b : skills)
        removeComponent(b);
    for (auto *b : potions)
        removeComponent(b);

    if (currentTab == Tab::Skill)
    {
        for (auto *b : skills)
            addComponent(b);
    }
    else if (currentTab == Tab::Potion)
    {
        for (auto *b : potions)
            addComponent(b);
    }
    else
    {
        chosenAction = Tab::Attack;
        selected.setText("Attack");
    }
}