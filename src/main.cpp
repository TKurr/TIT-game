
#include <SFML/Graphics.hpp>
#include "pages/PageManager.hpp"
#include "pages/IndexPage.hpp"
#include "pages/CreatePage.hpp"
#include "pages/LoadPage.hpp"
#include "pages/MainPage.hpp"
#include "pages/PausePage.hpp"
#include "pages/DungeonPage.hpp"
#include "pages/ShopPage.hpp"
#include "pages/ProfilePage.hpp"
#include "pages/InventoryPage.hpp"
#include "pages/ChamberPage.hpp"
#include "pages/ChamberPage2.hpp"
#include "pages/ChamberPage3.hpp"
#include "pages/ChamberPage4.hpp"

#include <iostream>
#include "Inventory/Backpack.hpp"
#include "Inventory/EquippedItems.hpp"
#include "CoreClasses/Items/Armor.hpp"
#include "CoreClasses/Items/Weapon.hpp"
#include "CoreClasses/Items/Pendant.hpp"
#include "CoreClasses/Effects/StatsEffect.hpp"
#include "CoreClasses/Effects/AttributeEffect.hpp"
#include "CoreClasses/Effects/BattleEffect.hpp"
#include "Shop/Shop.hpp"
#include <unordered_set>

#include "Database/Database.hpp"
#include "CoreClasses/Skills/Skill.hpp"
#include "CoreClasses/Skills/SkillTree.hpp"
#include "Units/Characters/Fighter.hpp"
#include "utils/Dialog.hpp"
// main.cpp
#include <SFML/Graphics.hpp>
#include <iostream>

/* ─── game-level headers ───────────────────────── */
#include "pages/PageManager.hpp"
#include "pages/IndexPage.hpp"
#include "pages/MainPage.hpp"
#include "pages/DungeonPage.hpp"
#include "pages/InventoryPage.hpp"
#include "pages/ShopPage.hpp"

#include "GameSessionManager/GameSessionManager.hpp"
#include "Database/Database.hpp"

/* ─── constants ────────────────────────────────── */
constexpr unsigned WIN_W = 800;
constexpr unsigned WIN_H = 600;
constexpr char FONT_PATH[] = "data/fonts/trajan.ttf";
constexpr char SAVE_ROOT[] = "data/saves";

// int main()
// {
//     Database db("config");
//     Character *player = db.getCharacter();
//     if (!player)
//     {
//         std::cerr << "Failed to load character.\n";
//         return 1;
//     }

//     DungeonC dungeon;
//     dungeon.enter(player);

//     while (true)
//     {
//         DungeonState ds = dungeon.getState();
//         if (ds == DungeonState::Failed)
//         {
//             std::cout << "** You have been defeated in the dungeon! **\n";
//             return 0;
//         }
//         if (ds == DungeonState::Cleared)
//         {
//             std::cout << "🎉 Congratulations! You cleared the entire dungeon! 🎉\n";
//             return 0;
//         }

//         Chamber *chamber = dungeon.getCurrentChamber();
//         ChamberState cs = chamber->getState();

//         if (!chamber->isStarted())
//         {
//             chamber->start();
//             std::cout << "\n=== New Chamber ===\n";
//             std::cout << "[Chamber Start]\n";
//         }

//         if (cs == ChamberState::Waiting)
//         {
//             auto &turn = chamber->getCurrentTurn();
//             chamber->dialog.push("[Auto] Player choosing action…");

//             const auto &skills = player->getSkillTree()->getCurrentSkills();
//             if (!skills.empty() && Random::RandomBool(0.5f))
//             {
//                 int idx = Random::RandomRange(0, (int)skills.size() - 1);
//                 Skill s = skills[idx];
//                 turn->chooseSkill(s);
//                 if (!s.getIsAoE() && !s.getIsSelf())
//                 {
//                     const auto &en = turn->getEnemies();
//                     if (!en.empty())
//                         turn->setTarget(en.front());
//                 }
//                 chamber->dialog.push("[Auto] Used skill: " + s.getName());
//             }
//             else
//             {
//                 turn->chooseAttack();
//                 chamber->dialog.push("[Auto] Used basic Attack");
//             }
//         }

//         chamber->update(db);
//         dungeon.update(db);

//         while (!chamber->dialog.empty())
//         {
//             std::cout << chamber->dialog.front() << "\n";
//             chamber->dialog.pop();
//         }
//     }
// }

//------------------------------------------------------------------
int main()
{
    std::cout << "[INIT] Creating SFML window...\n";
    sf::RenderWindow window({WIN_W, WIN_H}, "TIT GAME");
    window.setFramerateLimit(60);

    std::cout << "[INIT] Loading font from: " << FONT_PATH << '\n';
    sf::Font font;
    if (!font.loadFromFile(FONT_PATH))
    {
        std::cerr << "[ERROR] Failed to load font: " << FONT_PATH << '\n';
        return 1;
    }

    std::cout << "[INIT] Creating PageManager...\n";
    PageManager pageMgr(window, font);

    std::cout << "[INIT] Adding pages...\n";

    try
    {
        std::cout << "-> Adding IndexPage (0)...\n";
        pageMgr.addPage<IndexPage>(pageMgr, "data/assets/wallhaven-0wkko7.jpg");

        std::cout << "-> Adding CreatePage (1)...\n";
        pageMgr.addPage<CreatePage>(pageMgr, "data/assets/wallhaven-0wkko7.jpg");

        std::cout << "-> Adding LoadPage (2)...\n";
        pageMgr.addPage<LoadPage>(pageMgr, "data/assets/wallhaven-0wkko7.jpg");

        std::cout << "-> Adding MainPage (3)...\n";
        pageMgr.addPage<MainPage>(pageMgr, "data/assets/wallhaven-4dqldl.jpg");

        std::cout << "-> Adding PausePage (4)...\n";
        pageMgr.addPage<PausePage>(pageMgr, "data/assets/wallhaven-0wkko7.jpg");

        std::cout << "-> Adding DungeonPage (5)...\n";
        pageMgr.addPage<DungeonPage>(pageMgr, "data/assets/wallhaven-4yodzd.jpg");

        std::cout << "-> Adding ShopPage (6)...\n";
        pageMgr.addPage<ShopPage>(pageMgr, "data/assets/shop-bg.jpeg");

        std::cout << "-> Adding ProfilePage (7)...\n";
        pageMgr.addPage<ProfilePage>(pageMgr, "data/assets/wallhaven-0wkko7.jpg");

        std::cout << "-> Adding InventoryPage (8)...\n";
        pageMgr.addPage<InventoryPage>(pageMgr, "data/assets/inventory-bg.jpg");

        std::cout << "-> Adding ChamberPage (9)...\n";
        pageMgr.addPage<ChamberPage>(pageMgr, "data/assets/wallhaven-5dq2y9.png");
        std::cout << "-> Adding ChamberPage2 (10)...\n";
        pageMgr.addPage<ChamberPage2>(pageMgr, "data/assets/wallhaven-5dq2y9.png");
        std::cout << "-> Adding ChamberPage3 (11)...\n";
        pageMgr.addPage<ChamberPage3>(pageMgr, "data/assets/wallhaven-5dq2y9.png");
        std::cout << "-> Adding ChamberPage4 (12)...\n";
        pageMgr.addPage<ChamberPage4>(pageMgr, "data/assets/wallhaven-5dq2y9.png");

        std::cout << "-> Adding SkillTreePage (10)...\n";
        pageMgr.addPage<SkillTreePage>(pageMgr, "data/assets/wallhaven-5dq2y9.png");

        std::cout << "[INIT] All pages added successfully.\n";
    }
    catch (const std::exception &e)
    {
        std::cerr << "[ERROR] Exception during page creation: " << e.what() << '\n';
    }
    catch (...)
    {
        std::cerr << "[ERROR] Unknown error occurred during page creation.\n";
    }

    std::cout << "[INIT] Switching to IndexPage (0)...\n";
    pageMgr.switchTo(0);

    std::cout << "[MAIN] Entering main loop...\n";
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                std::cout << "[EVENT] Window close event detected.\n";
                window.close();
            }

            if (auto *pg = pageMgr.getCurrentPage())
            {
                pg->handleEvent(ev);
            }
        }

        if (auto *pg = pageMgr.getCurrentPage())
        {
            pg->update();
        }

        window.clear(sf::Color::Black);
        if (auto *pg = pageMgr.getCurrentPage())
        {
            pg->draw();
        }
        window.display();
    }

    std::cout << "[EXIT] Game exited successfully.\n";
    return 0;
}
// --------------------------------------------------------
// int main()
// {
//     Database db("config");
//     // load character from file
//     std::string filename = "data/character.txt";
//     Character *character = db.getCharacter();

//     std::string FOLDER_NAME = "config2";

//     std::cout
//         << "Character loaded: " << character->getName() << "\n";
//     std::cout << "Level: " << character->getLevel() << "\n";
//     std::cout << "Current Health: " << character->getCurrentHealth() << "\n";
//     std::cout << "Max Health: " << character->getMaxHealth() << "\n";
//     std::cout << "Current Mana: " << character->getCurrentMana() << "\n";
//     std::cout << "Max Mana: " << character->getMaxMana() << "\n";
//     std::cout << "Attack Damage: " << character->getBaseAttack() << "\n";
//     std::cout << "Mastery: " << character->getMastery() << "\n";
//     std::cout << "Experience: " << character->getExp() << "\n";
//     std::cout << "Max Experience: " << character->getMaxExp() << "\n";
//     std::cout << "Stats: " << character->getStats().toString() << "\n";
//     character->getEquippedItems().printEquippedItems();
//     std::cout << "\n";
//     std::cout << "Skill Tree: \n";
//     character->getSkillTree()->printTree(character->getSkillTree()->getRoot());
//     std::cout << "\n";
//     std::cout << "Current Skills: \n";
//     for (const Skill &s : character->getSkillTree()->getCurrentSkills())
//     {
//         std::cout << "- " << s.getName() << " (" << s.getId() << ")\n";
//     }
// }
//------------------------------------------------------------------------------------
// int main()
// {
//     Database db;
//     Shop shop;
//     // load character from file
//     std::string filename = "data/character.txt";
//     Character *character = nullptr;

//     // 1. Load all available items
//     std::string fileItems = "data/item.txt";
//     db.loadItemsFromFile(fileItems);
//     // db.saveItemsToFile("data/saves/" + saveLocation + "/item.txt", db.getAllItems());

//     db.loadCharacterFromFile(filename, character);
//     db.loadShopItems("data/shop.txt", shop);

//     // for (const auto &shopItem : shop.getItemPool())
//     // {
//     //     Item *item = shopItem.item;
//     //     std::cout << "- " << item->getName()
//     //               << " | Rarity: " << static_cast<int>(item->getRarity())
//     //               << " | BasePrice: " << shopItem.basePrice
//     //               << " | Stock: " << shopItem.stock << std::endl;
//     // }

//     // std::cout << "\n=== SHOP RESTOCK (Randomized for Display) ===" << std::endl;
//     shop.restock();
//     shop.displayShopItems();

//     // Backpack backpack;
//     // db.loadBackpackItems("data/backpack.txt", backpack);
//     // backpack.printInventory();

//     std::cout
//         << "Character loaded: " << character->getName() << "\n";
//     std::cout << "Level: " << character->getLevel() << "\n";
//     std::cout << "Current Health: " << character->getCurrentHealth() << "\n";
//     std::cout << "Max Health: " << character->getMaxHealth() << "\n";
//     std::cout << "Current Mana: " << character->getCurrentMana() << "\n";
//     std::cout << "Max Mana: " << character->getMaxMana() << "\n";
//     std::cout << "Attack Damage: " << character->getBaseAttack() << "\n";
//     std::cout << "Mastery: " << character->getMastery() << "\n";
//     std::cout << "Experience: " << character->getExp() << "\n";
//     std::cout << "Max Experience: " << character->getMaxExp() << "\n";
//     std::cout << "Stats: " << character->getStats().toString() << "\n";
//     character->getEquippedItems().printEquippedItems();
//     std::cout << "\n";
//     std::cout << "Skill Tree: \n";
//     character->getSkillTree()->printTree(character->getSkillTree()->getRoot());
//     std::cout << "\n";
//     std::cout << "Current Skills: \n";
//     for (const Skill &s : character->getSkillTree()->getCurrentSkills())
//     {
//         std::cout << "- " << s.getName() << " (" << s.getId() << ")\n";
//     }
//     std::string FILE_NAME = "data/saves/config/character.txt";
//     db.saveCharacter(FILE_NAME, character);
//     db.saveEquippedItems("data/saves/config/equipped.txt", character->getEquippedItems());
//     db.saveShopItems("data/saves/config/shop.txt", shop);
//     Stats stats;
//     EquippedItems equipped;

// // ========== TESTING HELPER FUNCTION ==========
// auto testClass = [&](const std::string &className, SkillTree *tree, Fighter &character, const std::vector<std::string> &skillIdsToUnlock)
// {
//     std::cout << "\n========== TESTING: " << className << " ==========\n";
//     character.setMastery(30);
//     std::cout << "Initial Mastery: " << character.getMastery() << "\n";

//     std::cout << "\n=== Initial Skill Tree ===\n";
//     tree->printTree(tree->getRoot());

//     for (const std::string &skillId : skillIdsToUnlock)
//     {
//         SkillNode *node = tree->findSkill(skillId);
//         std::string skillName = (node ? node->getSkill()->getName() : "Unknown Skill");

//         std::cout << "\n🔓 Attempting to unlock '" << skillName << "' (" << skillId << ")...\n";
//         bool success = tree->unlockSkill(skillId, &character);
//         std::cout << (success ? "✅ Success\n" : "❌ Failed\n");
//         std::cout << "Remaining Mastery: " << character.getMastery() << "\n";

//         std::cout << "\nUpdated Skill Tree:\n";
//         tree->printTree(tree->getRoot());
//     }

//     std::cout << "\n📦 Unlocked Skills:\n";
//     for (const Skill &s : tree->getCurrentSkills())
//     {
//         std::cout << "- " << s.getName() << " (" << s.getId() << ")\n";
//     }

//     std::cout << "\n🎯 Active Skills:\n";
//     for (const Skill &s : tree->findActiveSkills())
//     {
//         std::cout << "- " << s.getName() << " (" << s.getId() << ")\n";
//     }

//     std::cout << "\n🔁 Resetting Skill Tree...\n";
//     tree->resetTree(&character);
//     std::cout << "Mastery after reset: " << character.getMastery() << "\n";
//     std::cout << "=== Tree After Reset ===\n";
//     tree->printTree(tree->getRoot());
// };

// // ========== FIGHTER TEST ==========
// auto *fighterTree = SkillTree::createFighterSkillTree();
// Fighter fighter("Fighter", 1, 100, 100, 5, 50, 50, 3, stats, 15, fighterTree, 0, 100, equipped, 100, 30, 0.2f);
// testClass("🛡️ Fighter", fighterTree, fighter, {"FS2", "SS1", "AS1", "GR2"});

// // ========== ASSASSIN TEST ==========
// auto *assassinTree = SkillTree::createAssassinSkillTree();
// Fighter assassin("Assassin", 1, 100, 100, 5, 50, 50, 3, stats, 15, assassinTree, 0, 100, equipped, 100, 30, 0.3f);
// testClass("🗡️ Assassin", assassinTree, assassin, {"CS1", "DT1", "DT2", "SSM", "GLK"});

// // ========== MAGE TEST ==========
// auto *mageTree = SkillTree::createMageSkillTree();
// Fighter mage("Mage", 1, 100, 100, 5, 50, 50, 3, stats, 15, mageTree, 0, 100, equipped, 100, 30, 0.25f);
// testClass("🧙‍♂️ Mage", mageTree, mage, {"FB1", "FS1", "MA1", "MB1", "MB2", "BK"});

// // ========== NECROMANCER TEST ==========
// auto *necromancerTree = SkillTree::createNecromancerSkillTree();
// Fighter necro("Necromancer", 1, 100, 100, 5, 50, 50, 3, stats, 15, necromancerTree, 0, 100, equipped, 100, 30, 0.2f);
// testClass("💀 Necromancer", necromancerTree, necro, {"SLP1", "SLP2", "CIN", "AN1", "HY1"});

// // ========== BERSERKER TEST ==========
// auto *berserkerTree = SkillTree::createBerserkerSkillTree();
// Fighter berserker("Berserker", 1, 100, 100, 5, 50, 50, 3, stats, 20, berserkerTree, 0, 100, equipped, 100, 30, 0.4f);
// testClass("🪓 Berserker", berserkerTree, berserker, {"BS2", "BS6", "BS7", "BS8"});

// delete tree; // cleanup

// Database db;
// std::string saveLocation = "config";

// // 1. Load all available items
// std::string fileItems = "data/item.txt";
// db.loadItemsFromFile(fileItems);
// // db.saveItemsToFile("data/saves/" + saveLocation + "/item.txt", db.getAllItems());

// // 2. Load Backpack
// Backpack backpack;
// std::string fileBackpack = "data/backpack.txt";
// db.loadBackpackItems(fileBackpack, backpack);
// // db.saveBackpackItems("data/saves/" + saveLocation + "/backpack.txt", backpack);

// sf::RenderWindow window(sf::VideoMode(800, 600), "TIT GAME");
// sf::Font font;

// if (!font.loadFromFile("data/fonts/arial.ttf"))
//     return 1;

// PageManager pageManager(window, font);

// Fighter nathan("Nathan", 1, 1, 1, 1, 1, 1, 1, Stats(1, 1, 1, 1), 100, (new SkillTree(Skill("TEST", "test", 1, 2, 3, 4.f, false, false))), 1, 1, EquippedItems(nullptr, nullptr, nullptr, nullptr, nullptr), 1, 1, 0.5f);

// pageManager.addPage<IndexPage>(pageManager, "data/assets/wallhaven-0wkko7.jpg");           // 0
// pageManager.addPage<CreatePage>(pageManager, "data/assets/wallhaven-0wkko7.jpg");          // 1
// pageManager.addPage<LoadPage>(pageManager, "data/assets/wallhaven-0wkko7.jpg");            // 2
// pageManager.addPage<MainPage>(pageManager, "data/assets/wallhaven-4dqldl.jpg");            // 3
// pageManager.addPage<PausePage>(pageManager, "data/assets/wallhaven-0wkko7.jpg");           // 4
// pageManager.addPage<DungeonPage>(pageManager, "data/assets/wallhaven-4yodzd.jpg");         // 5
// pageManager.addPage<ShopPage>(pageManager, "data/assets/shop-bg.jpeg");                    // 6
// pageManager.addPage<ProfilePage>(pageManager, "data/assets/wallhaven-0wkko7.jpg", nathan); // 7

// pageManager.switchTo(0);

// while (window.isOpen())
// {
//     sf::Event e;
//     while (window.pollEvent(e))
//     {
//         if (e.type == sf::Event::Closed)
//         {
//             window.close();
//         }

//         if (auto *page = pageManager.getCurrentPage())
//         {
//             page->handleEvent(e);
//         }
//     }

//     if (auto *page = pageManager.getCurrentPage())
//     {
//         page->update();
//     }

//     window.clear(sf::Color::Black);
//     if (auto *page = pageManager.getCurrentPage())
//     {
//         page->draw();
//     }
//     window.display();
// }
// return 0;

// // 3. Load Equipped Items
// EquippedItems equippedItems;
// std::string fileEquipped = "data/equipment.txt";
// db.loadEquippedItems(fileEquipped, equippedItems);

//     // 4. Print all loaded items
//     const std::vector<Item *> &items = db.getAllItems();
//     std::cout << "\n=== ALL ITEMS ===" << std::endl;
//     for (const auto &item : items)
//     {
//         std::cout << "Item ID: " << item->getId()
//                   << ", Name: " << item->getName()
//                   << ", Rarity: " << static_cast<int>(item->getRarity())
//                   << std::endl;

//         std::cout << "Effects: ";
//         std::vector<Effect *> effects = item->getEffects();
//         for (const auto &effect : effects)
//         {
//             if (effect != nullptr)
//             {
//                 std::cout << effect->getName() << " ";
//             }
//         }
//         std::cout << "\n";
//     }

//     // 5. Print Backpack and Equipped
//     backpack.printInventory();

//     equippedItems.printEquippedItems();

//     // 6. Load Shop
//     Shop shop;
//     std::string fileShop = "data/shop.txt";
//     db.loadShopItems(fileShop, shop);

//     // // 7. Simulate shop restock & print
//     std::cout << "\n=== SHOP ITEM POOL ===" << std::endl;

//     for (const auto &shopItem : shop.getItemPool())
//     {
//         Item *item = shopItem.item;
//         std::cout << "- " << item->getName()
//                   << " | Rarity: " << static_cast<int>(item->getRarity())
//                   << " | BasePrice: " << shopItem.basePrice
//                   << " | Stock: " << shopItem.stock << std::endl;
//     }

//     std::cout << "\n=== SHOP RESTOCK (Randomized for Display) ===" << std::endl;
//     shop.restock();
//     shop.displayShopItems();

//     std::cout << "\n=== SHOP RESTOCK (Randomized for Display) ===" << std::endl;
//     shop.restock();
//     shop.displayShopItems();

//     backpack.addGold(1000000);
//     shop.buyItem("IRN", 10, backpack);
//     shop.displayShopItems();
//     backpack.printInventory();

// 8. Load MobLoots
// std::vector<MobLoot*> mobLoots;
// db.loadMobLootFromFile("data/mobloot.txt", mobLoots);

// std::cout << "Successfully loaded mob loot data!\n";
// for (const auto& loot : mobLoots) {
//     std::cout << "Mob Name: " << loot->getName() << "\n";
//     std::cout << "Mob ID: " << loot->getItemID() << "\n";
//     std::cout << "Drop Rate: " << loot->getChance() << "%\n";
//     std::cout << "----------------------\n";
// }

// sf::RenderWindow window(sf::VideoMode(800, 600), "TIT GAME");
// sf::Font font;

// if (!font.loadFromFile("data/fonts/trajan.ttf"))
//     return 1;

// Database db;
// PageManager pageManager(window, font);
// Backpack backpack;
// EquippedItems equippedItems;
// Shop shop;

// db.loadItemsFromFile("data/item.txt");
// db.loadBackpackItems("data/backpack.txt", backpack);
// db.loadEquippedItems("data/equipment.txt", equippedItems);
// db.loadShopItems("data/shop.txt", shop);
// backpack.addGold(100000);

// Fighter nathan("Nathan", 1, 1, 1, 1, 1, 1, 1, Stats(1, 1, 1, 1), 100, (new SkillTree(Skill("TEST", "test", 1, 2, 3, 4.f, false, false))), 1, 1, EquippedItems(nullptr, nullptr, nullptr, nullptr, nullptr), 1, 1, 0.5f);

// pageManager.switchTo(0);

// while (window.isOpen())
// {
//     sf::Event e;
//     while (window.pollEvent(e))
//     {
//         if (e.type == sf::Event::Closed)
//         {
//             window.close();
//         }

//         if (auto *page = pageManager.getCurrentPage())
//         {
//             page->handleEvent(e);
//         }
//     }

//     if (auto *page = pageManager.getCurrentPage())
//     {
//         page->update();
//     }

//     window.clear(sf::Color::Black);
//     if (auto *page = pageManager.getCurrentPage())
//     {
//         page->draw();
//     }
//     window.display();
// }

// return 0;
// }