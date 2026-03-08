// pages/ChamberPage.cpp
#include "pages/ChamberPage.hpp"
#include <sstream>
#include <iomanip>

ChamberPage::ChamberPage(sf::RenderWindow &w,
                         sf::Font &f,
                         PageManager &pm,
                         const std::string &bg)
    : Page(w, f, pm, bg),
      logBox(w, f, "", {220, 420}, {560, 160},
             sf::Color(0, 0, 0, 170))
{

    initMobTextureMap();
    initCharTextureMap();
}

void ChamberPage::initMobTextureMap()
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

void ChamberPage::initCharTextureMap()
{
    charTextureMap = {
        {"Assassin", "data/assets/entities/assassin-backward.png"},
        {"Berserker", "data/assets/entities/berserker-backward.png"},
        {"Fighter", "data/assets/entities/fighter-backward.png"},
        {"Mage", "data/assets/entities/mage-backward.png"},
        {"Necromancer", "data/assets/entities/necromancer-backward.png"},
    };
}

void ChamberPage::onEnter()
{
    removeComponent(&logBox);
    /* ───── 1.  Clear old sprites ───────────────────────── */
    if (playerSprite)
    {
        removeComponent(playerSprite);
        delete playerSprite;
        playerSprite = nullptr;
    }
    for (auto *spr : mobSprites)
    {
        removeComponent(spr);
        delete spr;
    }
    mobSprites.clear();

    /* ───── 2.  Session & player sprite ─────────────────── */
    auto *session = pageManager.getSessionManager().getCurrentSession();
    if (!session)
    {
        return;
    }

    auto *player = session->getCharacter();
    if (player)
    {
        std::string key = player->getType(); // no “-backward” suffix

        auto it = charTextureMap.find(key);
        const std::string &path =
            it != charTextureMap.end() ? it->second
                                       : "data/assets/entities/fighter-backward.png";

        playerSprite = new CharacterSprite(window, font, path,
                                           {0.f, 300.f}, {200.f, 300.f});
        addComponent(playerSprite);
    }

    /* ───── 3.  Dungeon & chamber ───────────────────────── */
    auto *dungeon = session->getCurrentDungeon();
    if (!dungeon)
    {
        return;
    }

    auto *chamber = dungeon->getCurrentChamber();
    if (!chamber)
    {
        return;
    }
    chamber->update(*session);

    if (!chamber->isStarted())
    {
        chamber->start();
    }

    /* ───── 4.  Transfer dialog ─────────────────────────── */
    dialogQueue.clear();
    std::swap(dialogQueue, chamber->dialog);
    // std::cout << "  Dialog lines moved: " << dialogQueue.() << '\n';

    if (!dialogQueue.empty())
    {
        logBox.setText(dialogQueue.front());
        dialogQueue.pop();
    }
    else
    {
        logBox.setText("");
    }

    /* Click lambda ---------------------------------------------------- */
    logBox.setOnClick([this]()
                      {
        if (!dialogQueue.empty()) {
            logBox.setText(dialogQueue.front());
            dialogQueue.pop();
            return;
        }

        auto *session = pageManager.getSessionManager().getCurrentSession();
        if (!session) { return; }

        Dungeon *dungeon = session->getCurrentDungeon();
        if (!dungeon) { logBox.setText("No active dungeon."); return; }


        if (dungeon->getState() == DungeonState::Failed) {
            dungeon->reset();
            session->setCurrentDungeon(nullptr);
            pageManager.switchTo(3);
        } else {
            pageManager.switchTo(10);
        } });

    /* ───── 5.  Spawn mob sprites ───────────────────────── */
    const auto mobs = chamber->getMobs();

    float startX = 200.f, y = 250.f, spacing = 100.f;
    sf::Vector2f size{100.f, 150.f};

    for (size_t i = 0; i < mobs.size(); ++i)
    {
        Unit *mob = mobs[i];
        std::string type = mob->getType();
        auto it = mobTextureMap.find(type);
        const std::string &path = it != mobTextureMap.end()
                                      ? it->second
                                      : "data/assets/entities/default.png";

        auto *spr = new CharacterSprite(window, font, path,
                                        {startX + i * spacing, y}, size);
        addComponent(spr);
        mobSprites.push_back(spr);
    }

    addComponent(&logBox);
}