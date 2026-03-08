#pragma once

#include <vector>
#include <string>
#include <memory>
#include "CoreClasses/Effects/StatsEffect.hpp"
#include "CoreClasses/Effects/AttributeEffect.hpp"
#include "CoreClasses/Effects/BattleEffect.hpp"
#include "Inventory/Backpack.hpp"
#include "Inventory/EquippedItems.hpp"
#include "Shop/Shop.hpp"
#include "CoreClasses/Items/Item.hpp"
#include "CoreClasses/Items/Armor.hpp"
#include "CoreClasses/Items/Weapon.hpp"
#include "CoreClasses/Items/Pendant.hpp"
#include "CoreClasses/Items/Potion.hpp"
#include "Units/Mobs/MobLoot.hpp"
#include "Units/Characters/Fighter.hpp"
#include "Units/Characters/Mage.hpp"
#include "Units/Characters/Assassin.hpp"
#include "Units/Characters/Necromancer.hpp"
#include "Units/Characters/Berserker.hpp"
#include "CoreClasses/Skills/SkillTree.hpp"
#include "Dungeon/Dungeon.hpp"

#define EQUIPMENT_FILE "equipment.txt"
#define BACKPACK_FILE "backpack.txt"
#define SHOPITEMS_FILE "shop.txt"
#define CHARACTER_FILE "character.txt"
#define ITEM_FILE "item.txt"
#define MOBLOOT_FILE "mobloot.txt"
#define BASE_PATH "data"
#define SAVES_PATH "saves"

class Database
{
private:
    std::string name;
    std::vector<Item *> allItem = {};
    std::vector<MobLoot *> mobLoots = {};
    Character *character;
    Shop shop;
    std::vector<std::unique_ptr<Dungeon>> availableDungeons;
    Dungeon *currentDungeon = nullptr;

public:
    // ================= LOAD ==================
    Database(const std::string &);
    Database(Character *character);

    static std::vector<Effect *> loadEffects(const std::vector<std::string> &effectNames);
    std::vector<Item *> loadItemsFromFile(const std::string &);
    Backpack loadBackpackItems(const std::string &);
    EquippedItems loadEquippedItems(const std::string &);
    Shop loadShopItems(const std::string &);
    std::vector<MobLoot *> loadMobLootFromFile(const std::string &);
    Character *loadCharacterFromFile(const std::string &);

    // ================= SAVE =====================
    void saveAll(const std::string &);
    void saveBackpackItems(const std::string &);
    void saveShopItems(const std::string &);
    void saveEquippedItems(const std::string &);
    void saveCharacter(const std::string &);

    // ================== HELPERS ==================
    static Rarity stringToRarity(const std::string &rarity);
    static std::string rarityToString(Rarity rarity);
    const std::vector<Item *> &getAllItems() const;
    Item *getItemById(const std::string &id) const;

    Backpack &getBackpack();
    EquippedItems &getEquippedItems();
    Shop &getShop();

    Character *getCharacter();
    std::vector<Item *> &getAllItem();
    std::vector<MobLoot *> &getMobLoots();
    std::string getName();

    // ============= DUNGEON ======================
    void initDefaultDungeons(); // Call this in constructor or manually
    std::vector<std::unique_ptr<Dungeon>> &getAvailableDungeons();
    void setCurrentDungeon(Dungeon *dungeon);
    Dungeon *getCurrentDungeon() const;
};
