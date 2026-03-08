
#include "Database/Database.hpp"
#include <fstream>
#include <exception>
#include <istream>
#include <iostream>
#include <initializer_list>

Database::Database(const std::string &folderName)
{
    currentDungeon = nullptr;
    name = folderName;
    // if (folderName == "default")
    // {
    //     throw std::runtime_error("Cannot save to default config folder!");
    // }
    this->allItem = loadItemsFromFile("default");
    this->shop = loadShopItems(folderName);
    this->mobLoots = loadMobLootFromFile("default");
    this->character = loadCharacterFromFile(folderName);
    initDefaultDungeons();
}

Database::Database(Character *character)
{
    name = "default";
    currentDungeon = nullptr;
    this->allItem = loadItemsFromFile("default");
    this->mobLoots = loadMobLootFromFile("default");
    this->character = character;
    this->shop = loadShopItems("default");
    initDefaultDungeons();
}

std::string Database::getName()
{
    return name;
}

void Database::initDefaultDungeons()
{
    availableDungeons.clear();
    availableDungeons.push_back(std::make_unique<DungeonE>());
    availableDungeons.push_back(std::make_unique<DungeonD>());
    availableDungeons.push_back(std::make_unique<DungeonC>());
    availableDungeons.push_back(std::make_unique<DungeonB>());
    availableDungeons.push_back(std::make_unique<DungeonA>());
    availableDungeons.push_back(std::make_unique<DungeonS>());
    availableDungeons.push_back(std::make_unique<DungeonSpecial>());
}

std::vector<std::unique_ptr<Dungeon>> &Database::getAvailableDungeons()
{
    return availableDungeons;
}

void Database::setCurrentDungeon(Dungeon *dungeon)
{
    currentDungeon = dungeon;
}

Dungeon *Database::getCurrentDungeon() const
{
    return currentDungeon;
}

Rarity Database::stringToRarity(const std::string &rarity)
{
    if (rarity == "E")
        return Rarity::COMMON;
    if (rarity == "D")
        return Rarity::UNCOMMON;
    if (rarity == "C")
        return Rarity::RARE;
    if (rarity == "B")
        return Rarity::EPIC;
    if (rarity == "A")
        return Rarity::LEGENDARY;
    if (rarity == "S")
        return Rarity::MYTHIC;
    throw UnknownRarityException();
}

std::string Database::rarityToString(Rarity rarity)
{
    switch (rarity)
    {
    case Rarity::MYTHIC:
        return "S";
    case Rarity::LEGENDARY:
        return "A";
    case Rarity::EPIC:
        return "B";
    case Rarity::RARE:
        return "C";
    case Rarity::UNCOMMON:
        return "D";
    case Rarity::COMMON:
        return "E";
    default:
        return "E";
    }
}

inline std::string joinPath(const std::string &a, const std::string &b)
{
    if (a.empty())
        return b;
    if (a.back() == '/' || a.back() == '\\')
        return a + b;
    return a + "/" + b;
}

inline std::string joinPath(const std::string &single)
{
    return single;
}

template <typename... Args>
std::string joinPath(const std::string &first, const Args &...rest)
{
    return joinPath(first, joinPath(rest...));
}

// ================= LOAD EFFECTS ==================
std::vector<Effect *> Database::loadEffects(const std::vector<std::string> &effectNames)
{
    std::vector<Effect *> effects;
    Effect *effect;
    for (const auto &effectName : effectNames)
    {
        if (effectName != "-")
        {
            effect = nullptr;
            if (effectName == "Stun")
            {
                effect = new StunEffect("Stun", "Musuh skip n turn", 3, false, false, 0);
            }
            else if (effectName == "Reflect")
            {
                effect = new ReflectEffect("Reflect", "Damage dibalikkan", 2, false, false, 0);
            }
            else if (effectName == "Poison")
            {
                effect = new PoisonEffect("Poison", "DoT effect", 4, false, true, 0.05);
            }
            else if (effectName == "Burn")
            {
                effect = new BurnEffect("Burn", "DoT effect", 3, false, false, 10);
            }
            else if (effectName == "Sleep")
            {
                effect = new SleepEffect("Sleep", "Musuh skip n turn, klo diserang efeknya ilang", 2, false, false, 0);
            }
            else if (effectName == "Blind")
            {
                effect = new BlindEffect("Blind", "Mengurangi hit chance musuh", 1, false, false, 0);
            }
            else if (effectName == "DoubleAction")
            {
                effect = new DoubleActionEffect("DoubleAction", "Mendapat extra action", 1, false, false, 0);
            }
            else if (effectName == "Confused")
            {
                effect = new ConfusedEffect("Confused", "Musuh bisa menarget temannya", 2, false, false, 0);
            }
            else if (effectName == "Immunity")
            {
                effect = new ImmunityEffect("Immunity", "Imun ke battleEffects", 3, false, false, 0);
            }
            else if (effectName == "Corrosion")
            {
                effect = new CorrosionEffect("Corrosion", "DoT effect", 3, false, true, 0.05);
            }
            else if (effectName == "HealthStolen")
            {
                effect = new HealthStolenEffect("HealthStolen", "Next turn, ngambil nyawa kita", 4, false, false, 100);
            }
            // Attribute Effects
            else if (effectName == "HealthBoostEffect")
            {
                effect = new HealthBoostEffect("HealthBoost", "Meningkatkan Health", 5, true, false, 50);
            }
            else if (effectName == "ManaBoostEffect")
            {
                effect = new ManaBoostEffect("ManaBoost", "Meningkatkan Mana", 5, true, false, 30);
            }
            else if (effectName == "DamageBoost")
            {
                effect = new DamageBoost("DamageBoost", "Meningkatkan Damage", 5, true, true, 1.2);
            }
            else if (effectName == "CriticalRateBoost")
            {
                effect = new CriticalRateBoost("CriticalRateBoost", "Meningkatkan Critical Rate", 5, true, true, 1.1);
            }
            else if (effectName == "CriticalDamageBoost")
            {
                effect = new CriticalDamageBoost("CriticalDamageBoost", "Meningkatkan Critical Damage", 5, true, true, 1.5);
            }
            // Stats Effects
            else if (effectName == "ModifyStrengthEffect")
            {
                effect = new ModifyStrengthEffect("ModifyStrengthEffect", "Meningkatkan Strength", 5, true, false, 10);
            }
            else if (effectName == "ModifyAgilityEffect")
            {
                effect = new ModifyAgilityEffect("ModifyAgilityEffect", "Meningkatkan Agility", 5, true, false, 10);
            }
            else if (effectName == "ModifyIntelligenceEffect")
            {
                effect = new ModifyIntelligenceEffect("ModifyIntelligenceEffect", "Meningkatkan Intelligence", 5, true, false, 10);
            }
            else if (effectName == "ModifyDefenseEffect")
            {
                effect = new ModifyDefenseEffect("ModifyDefenseEffect", "Meningkatkan Defense", 5, true, false, 10);
            }
            else if (effectName == "ModifyAllStatsEffect")
            {
                effect = new ModifyAllStatsEffect("ModifyAllStatsEffect", "Meningkatkan semua stats", 5, true, false, 20);
            }
            else
                continue;
        }
        if (effect == nullptr)
        {
            continue;
        }
        effects.push_back(effect);
        effect = nullptr;
    }
    return effects;
}

// ================= LOAD ITEMS ==================
std::vector<Item *> Database::loadItemsFromFile(const std::string &folderName)
{
    std::vector<Item *> allItem;

    std::ifstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, ITEM_FILE));

    if (!file.is_open())
    {
        throw FileOpenException();
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream iss(line);
        std::string id, name, type, rarityStr, effectStr;
        int baseValue;

        iss >> id >> name >> type >> rarityStr >> baseValue;
        Rarity rarity = Database::stringToRarity(rarityStr);

        std::vector<std::string> effectNames;
        while (iss >> effectStr)
        {
            if (effectStr == "-")
                continue;
            effectNames.push_back(effectStr);
        }

        std::vector<Effect *> effects = loadEffects(effectNames);

        Item *item = nullptr;
        if (type == "Weapon")
            item = new Weapon(id, name, rarity, baseValue);
        else if (type == "Head")
            item = new Armor(id, name, rarity, ArmorPart::HEAD, baseValue);
        else if (type == "Chest")
            item = new Armor(id, name, rarity, ArmorPart::CHEST, baseValue);
        else if (type == "Foot")
            item = new Armor(id, name, rarity, ArmorPart::FOOT, baseValue);
        else if (type == "Pendant")
            item = new Pendant(id, name, rarity);
        else if (type == "Potion")
            item = new Potion(id, name, rarity, true);

        if (item != nullptr)
        {
            for (auto effect : effects)
                item->addEffect(effect);

            allItem.push_back(item);
        }
    }

    file.close();
    return allItem;
}

// ================= LOAD INVENTORY ==================
Backpack Database::loadBackpackItems(const std::string &folderName)
{
    Backpack backpack;
    bool first = true;
    int gold;
    try
    {
        std::ifstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, BACKPACK_FILE));
        if (!file.is_open())
        {
            throw FileOpenException();
        }

        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty() || line[0] == '#')
                continue;

            std::istringstream iss(line);
            int row, col, quantity;
            std::string itemId;

            if (first)
            {
                std::cout << "yey" << std::endl;
                iss >> gold;
                first = false;
                continue;
            }

            if (!(iss >> row >> col >> itemId >> quantity))
            {
                throw InvalidLineFormatException();
            }

            if (quantity > 64)
            {
                throw InvalidQuantityException();
            }

            Item *item = this->getItemById(itemId);
            if (item == nullptr)
            {
                throw ItemNotFoundException();
            }
            Slot &slot = backpack.getSlot(row, col);
            slot.setItem(item);
            slot.setCount(quantity);
        }
        backpack.addGold(gold);
    }
    catch (const FileOpenException &e)
    {
        std::cerr << "Error loading backpack items: " << e.what() << std::endl;
    }
    return backpack;
}

// ================= LOAD EQUIPPED ==================
EquippedItems Database::loadEquippedItems(const std::string &folderName)
{
    EquippedItems equippedItems;
    try
    {
        std::ifstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, EQUIPMENT_FILE));
        if (!file.is_open())
        {
            throw FileOpenException();
        }
        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty() || line[0] == '#')
                continue;
            std::stringstream iss(line);

            std::string slotName, itemId;

            if (!(iss >> slotName >> itemId))
            {
                throw InvalidLineFormatException();
            }

            if (itemId == "-")
                continue;

            Item *item = this->getItemById(itemId);
            if (item == nullptr)
            {
                throw ItemNotFoundException();
            }

            if (Weapon *weaponPtr = dynamic_cast<Weapon *>(item))
            {
                equippedItems.setEquippedItems(EquipSlot::WEAPON, weaponPtr);
            }
            else if (Armor *armorPtr = dynamic_cast<Armor *>(item))
            {
                if (armorPtr->getArmorPart() == ArmorPart::HEAD)
                {
                    equippedItems.setEquippedItems(EquipSlot::ARMOR_HEAD, armorPtr);
                }
                else if (armorPtr->getArmorPart() == ArmorPart::CHEST)
                {
                    equippedItems.setEquippedItems(EquipSlot::ARMOR_CHEST, armorPtr);
                }
                else if (armorPtr->getArmorPart() == ArmorPart::FOOT)
                {
                    equippedItems.setEquippedItems(EquipSlot::ARMOR_FOOT, armorPtr);
                }
            }
            else if (Pendant *pendantPtr = dynamic_cast<Pendant *>(item))
            {
                equippedItems.setEquippedItems(EquipSlot::PENDANT, pendantPtr);
            }
            else
            {
                throw InvalidItemTypeException();
            }
        }
    }
    catch (const FileOpenException &e)
    {
        std::cerr << "Error loading equipped items: " << e.what() << std::endl;
    }
    return equippedItems;
}

Shop Database::loadShopItems(const std::string &folderName)
{
    Shop shop;
    try
    {
        std::ifstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, SHOPITEMS_FILE));
        if (!file.is_open())
        {
            throw FileOpenException();
        }
        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty() || line[0] == '#')
                continue;

            std::stringstream iss(line);
            std::string itemName, rarityStr;
            int basePrice, stock;

            if (!(iss >> itemName >> rarityStr >> basePrice >> stock))
            {
                throw InvalidLineFormatException();
            }

            Item *match = nullptr;
            for (Item *item : this->allItem)
            {
                if (item != nullptr && item->getName() == itemName && item->getRarity() == stringToRarity(rarityStr))
                {
                    match = item;
                    break;
                }
            }
            if (match == nullptr)
            {
                throw ItemNotFoundException();
            }

            shop.addItemToPool(match, basePrice, stock);
        }

        file.close();
    }
    catch (const FileOpenException &e)
    {
        std::cerr << e.what() << std::endl;
    }
    return shop;
};

std::vector<MobLoot *> Database::loadMobLootFromFile(const std::string &folderName)
{
    std::vector<MobLoot *> mobLoots = {};
    std::ifstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, MOBLOOT_FILE));
    if (!file.is_open())
    {
        throw FileOpenException();
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream iss(line);
        std::string name, id;
        float chance;

        iss >> name >> id >> chance;
        mobLoots.push_back(new MobLoot(name, id, chance));
    }

    file.close();
    return mobLoots;
}

Character *Database::loadCharacterFromFile(const std::string &folderName)
{
    Backpack backpack = loadBackpackItems(folderName);
    EquippedItems equippedItems = loadEquippedItems(folderName);

    std::ifstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, CHARACTER_FILE));
    if (!file.is_open())
    {
        throw FileOpenException();
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream iss(line);
        std::string type, name, skillId;
        int level, maxHealth, healthRegen, maxMana, manaRegen, strength, agility, intelligence, defense, attackDamage, exp, maxExp, mastery;

        iss >> type >> name >> level >> maxHealth >> healthRegen >> maxMana >> manaRegen >> strength >> agility >> intelligence >> defense >> attackDamage >> exp >> maxExp >> mastery;

        if (type == "Fighter")
        {
            float blockChance;
            iss >> blockChance;

            std::vector<std::string> skillIds;
            while (iss >> skillId)
            {
                if (skillId == "-")
                    break;
                skillIds.push_back(skillId);
            }
            SkillTree *tree = SkillTree::createFighterSkillTree();
            for (const std::string &id : skillIds)
            {
                SkillNode *node = tree->findSkill(id);
                if (node)
                {
                    node->setUnlocked(true);
                }
                else
                {
                    std::cerr << "Skill not found: " << id << "\n";
                }
            }

            Fighter *fighter = new Fighter(name, level, maxHealth, maxHealth, healthRegen, maxMana, maxMana, manaRegen, Stats(strength, agility, intelligence, defense), attackDamage, tree, exp, maxExp, equippedItems, mastery, blockChance);
            fighter->setBackpack(backpack);
            character = fighter;
        }
        else if (type == "Mage")
        {
            int extraMana;
            iss >> extraMana;

            std::vector<std::string> skillIds;
            while (iss >> skillId)
            {
                if (skillId == "-")
                    break;
                skillIds.push_back(skillId);
            }
            SkillTree *tree = SkillTree::createMageSkillTree();
            for (const std::string &id : skillIds)
            {
                SkillNode *node = tree->findSkill(id);
                if (node)
                {
                    node->setUnlocked(true);
                }
                else
                {
                    std::cerr << "Skill not found: " << id << "\n";
                }
            }

            Mage *mage = new Mage(name, level, maxHealth, maxHealth, healthRegen, maxMana, maxMana, manaRegen, Stats(strength, agility, intelligence, defense), attackDamage, tree, exp, maxExp, equippedItems, mastery, extraMana);
            mage->setBackpack(backpack);
            character = mage;
        }
        else if (type == "Assassin")
        {
            float criticalChance, criticalMultiplier;
            iss >> criticalChance >> criticalMultiplier;

            std::vector<std::string> skillIds;
            while (iss >> skillId)
            {
                if (skillId == "-")
                    break;
                skillIds.push_back(skillId);
            }
            SkillTree *tree = SkillTree::createAssassinSkillTree();
            for (const std::string &id : skillIds)
            {
                SkillNode *node = tree->findSkill(id);
                if (node)
                {
                    node->setUnlocked(true);
                }
                else
                {
                    std::cerr << "Skill not found: " << id << "\n";
                }
            }

            Assassin *assassin = new Assassin(name, level, maxHealth, maxHealth, healthRegen, maxMana, maxMana, manaRegen, Stats(strength, agility, intelligence, defense), attackDamage, tree, exp, maxExp, equippedItems, mastery);
            assassin->setBackpack(backpack);

            character = assassin;
        }
        else if (type == "Necromancer")
        {
            int summon;
            float summonChance;
            iss >> summon >> summonChance;

            std::vector<std::string> skillIds;
            while (iss >> skillId)
            {
                if (skillId == "-")
                    break;
                skillIds.push_back(skillId);
            }
            SkillTree *tree = SkillTree::createNecromancerSkillTree();
            for (const std::string &id : skillIds)
            {
                SkillNode *node = tree->findSkill(id);
                if (node)
                {
                    node->setUnlocked(true);
                }
                else
                {
                    std::cerr << "Skill not found: " << id << "\n";
                }
            }

            Necromancer *necromancer = new Necromancer(name, level, maxHealth, maxHealth, healthRegen, maxMana, maxMana, manaRegen, Stats(strength, agility, intelligence, defense), attackDamage, tree, exp, maxExp, equippedItems, mastery, summon, summonChance);
            necromancer->setBackpack(backpack);
            character = necromancer;
        }
        else if (type == "Berserker")
        {
            float rageMultiplier;
            iss >> rageMultiplier;

            std::vector<std::string> skillIds;
            while (iss >> skillId)
            {
                if (skillId == "-")
                    break;
                skillIds.push_back(skillId);
            }
            SkillTree *tree = SkillTree::createBerserkerSkillTree();
            for (const std::string &id : skillIds)
            {
                SkillNode *node = tree->findSkill(id);
                if (node)
                {
                    node->setUnlocked(true);
                }
                else
                {
                    std::cerr << "Skill not found: " << id << "\n";
                }
            }

            Berserker *berserker = new Berserker(name, level, maxHealth, maxHealth, healthRegen, maxMana, maxMana, manaRegen, Stats(strength, agility, intelligence, defense), attackDamage, tree, exp, maxExp, equippedItems, mastery, rageMultiplier);
            berserker->setBackpack(backpack);
            character = berserker;
        }
    }
    file.close();
    if (!character)
        throw std::runtime_error("No character data found in " + folderName);
    std::cout << "load character debug\n";
    character->getEquippedItemsRef()
        .updateEquippedEffects(character);
    return character;
}

// ================== SAVE =====================
#include <fstream>

#include "Inventory/Backpack.hpp"
#include "Exception.hpp"
#include <filesystem>

void Database::saveAll(const std::string &folderName)
{
    std::string path = joinPath(BASE_PATH, SAVES_PATH, folderName);
    if (!std::filesystem::exists(path)){
        if (std::filesystem::create_directory(joinPath(BASE_PATH, SAVES_PATH, folderName))) {
            std::cout << "Folder created: " << folderName << std::endl;
            std::ofstream file1(joinPath(path, BACKPACK_FILE));
            std::ofstream file2(joinPath(path, CHARACTER_FILE));
            std::ofstream file3(joinPath(path, SHOPITEMS_FILE));
            std::ofstream file4(joinPath(path, EQUIPMENT_FILE));
        } else {
            std::cerr << "Failed to create folder." << std::endl;
        }
    }
    saveBackpackItems(folderName);
    saveCharacter(folderName);
    saveShopItems(folderName);
    saveEquippedItems(folderName);
}

void Database::saveBackpackItems(const std::string &folderName)
{
    Backpack backpack = character->getBackpack();
    std::ofstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, BACKPACK_FILE));
    if (!file.is_open())
    {
        throw FileOpenException();
    }
    file << backpack.getGold() << '\n';
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            const Slot &slot = backpack.getSlot(row, col);
            if (!slot.isEmpty())
            {
                file << row << ' '
                     << col << ' '
                     << slot.getItem()->getId() << ' '
                     << slot.getCount() << '\n';
            }
        }
    }
    file.close();
}

void Database::saveShopItems(const std::string &folderName)
{
    std::ofstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, SHOPITEMS_FILE));
    if (!file.is_open())
    {
        throw FileOpenException();
    }

    std::vector<Shop::ShopItem> &itemPool = shop.getCurrentShopItems();
    for (auto &shopItem : itemPool)
    {
        file << shopItem.item->getName() << ' '
             << rarityToString(shopItem.item->getRarity()) << ' '
             << shopItem.basePrice << ' '
             << shopItem.stock << '\n';
    }
    file.close();
}

void Database::saveEquippedItems(const std::string &folderName)
{
    EquippedItems equippedItems = character->getEquippedItems();
    std::ofstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, EQUIPMENT_FILE));
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open file for saving equipped items.");
    }

    file << "WEAPON " << (equippedItems.getEquippedItem(EquipSlot::WEAPON) ? equippedItems.getEquippedItem(EquipSlot::WEAPON)->getId() : "") << "\n";
    file << "ARMOR_HEAD " << (equippedItems.getEquippedItem(EquipSlot::ARMOR_HEAD) ? equippedItems.getEquippedItem(EquipSlot::ARMOR_HEAD)->getId() : "") << "\n";
    file << "ARMOR_CHEST " << (equippedItems.getEquippedItem(EquipSlot::ARMOR_CHEST) ? equippedItems.getEquippedItem(EquipSlot::ARMOR_CHEST)->getId() : "") << "\n";
    file << "ARMOR_FOOT " << (equippedItems.getEquippedItem(EquipSlot::ARMOR_FOOT) ? equippedItems.getEquippedItem(EquipSlot::ARMOR_FOOT)->getId() : "") << "\n";
    file << "PENDANT " << (equippedItems.getEquippedItem(EquipSlot::PENDANT) ? equippedItems.getEquippedItem(EquipSlot::PENDANT)->getId() : "") << "\n";

    file.close();
}

void Database::saveCharacter(const std::string &folderName)
{
    std::ofstream file(joinPath(BASE_PATH, SAVES_PATH, folderName, CHARACTER_FILE));
    if (!file.is_open())
    {
        std::cout << "Failed to open file for saving character." << std::endl;
        return;
    }
    std::cout << "Saving character to file: " << joinPath(BASE_PATH, SAVES_PATH, folderName, CHARACTER_FILE) << std::endl;
    // Cek tipe menggunakan dynamic_cast
    if (Fighter *f = dynamic_cast<Fighter *>(character))
    {
        file << "Fighter ";
        file << f->getName() << " "
             << f->getLevel() << " "
             << f->getMaxHealth() << " "
             << f->getHealthRegen() << " "
             << f->getMaxMana() << " "
             << f->getManaRegen() << " "
             << f->getStats().getBaseStrength() << " "
             << f->getStats().getBaseAgility() << " "
             << f->getStats().getBaseIntelligence() << " "
             << f->getStats().getBaseDefense() << " "
             << f->getBaseAttack() << " "
             << f->getExp() << " "
             << f->getMaxExp() << " "
             << f->getMastery() << " "
             << f->getBlockChance() << " ";
    }
    else if (Mage *m = dynamic_cast<Mage *>(character))
    {
        file << "Mage ";
        file << m->getName() << " "
             << m->getLevel() << " "
             << m->getMaxHealth() << " "
             << m->getHealthRegen() << " "
             << m->getMaxMana() << " "
             << m->getManaRegen() << " "
             << m->getStats().getBaseStrength() << " "
             << m->getStats().getBaseAgility() << " "
             << m->getStats().getBaseIntelligence() << " "
             << m->getStats().getBaseDefense() << " "
             << m->getBaseAttack() << " "
             << m->getExp() << " "
             << m->getMaxExp() << " "
             << m->getMastery() << " "
             << m->getExtraMana() << " ";
    }
    else if (Assassin *a = dynamic_cast<Assassin *>(character))
    {
        file << "Assassin ";
        file << a->getName() << " "
             << a->getLevel() << " "
             << a->getMaxHealth() << " "
             << a->getHealthRegen() << " "
             << a->getMaxMana() << " "
             << a->getManaRegen() << " "
             << a->getStats().getBaseStrength() << " "
             << a->getStats().getBaseAgility() << " "
             << a->getStats().getBaseIntelligence() << " "
             << a->getStats().getBaseDefense() << " "
             << a->getBaseAttack() << " "
             << a->getExp() << " "
             << a->getMaxExp() << " "
             << a->getMastery() << " ";
    }
    else if (Necromancer *n = dynamic_cast<Necromancer *>(character))
    {
        file << "Necromancer ";
        file << n->getName() << " "
             << n->getLevel() << " "
             << n->getMaxHealth() << " "
             << n->getHealthRegen() << " "
             << n->getMaxMana() << " "
             << n->getManaRegen() << " "
             << n->getStats().getBaseStrength() << " "
             << n->getStats().getBaseAgility() << " "
             << n->getStats().getBaseIntelligence() << " "
             << n->getStats().getBaseDefense() << " "
             << n->getBaseAttack() << " "
             << n->getExp() << " "
             << n->getMaxExp() << " "
             << n->getMastery() << " "
             << n->getSummon() << " "
             << n->getSummonChance() << " ";
    }
    else if (Berserker *b = dynamic_cast<Berserker *>(character))
    {
        file << "Berserker ";
        file << b->getName() << " "
             << b->getLevel() << " "
             << b->getMaxHealth() << " "
             << b->getHealthRegen() << " "
             << b->getMaxMana() << " "
             << b->getManaRegen() << " "
             << b->getStats().getBaseStrength() << " "
             << b->getStats().getBaseAgility() << " "
             << b->getStats().getBaseIntelligence() << " "
             << b->getStats().getBaseDefense() << " "
             << b->getBaseAttack() << " "
             << b->getExp() << " "
             << b->getMaxExp() << " "
             << b->getMastery() << " "
             << b->getRageMultiplier() << " ";
    }
    else
    {
        std::cerr << "Unknown character type!" << std::endl;
        return;
    }

    // Tulis semua skill yang sudah unlocked
    std::vector<Skill> unlocked = character->getSkillTree()->getUnlockedSkills();
    for (const Skill &s : unlocked)
    {
        file << s.getId() + " ";
    }
    file << "-\n";
    file.close();
}

// ================= GETTERS =================
const std::vector<Item *> &Database::getAllItems() const
{
    return allItem;
}

Item *Database::getItemById(const std::string &id) const
{
    for (Item *item : this->allItem)
    {
        if (item != nullptr && item->getId() == id)
        {
            return item;
        }
    }
    return nullptr;
}

Backpack &Database::getBackpack()
{
    return character->getBackpackRef();
}
EquippedItems &Database::getEquippedItems()
{
    return character->getEquippedItemsRef();
}

Character *Database::getCharacter()
{
    return character;
}

Shop &Database::getShop()
{
    return shop;
}

std::vector<Item *> &Database::getAllItem()
{
    return allItem;
}

std::vector<MobLoot *> &Database::getMobLoots()
{
    return mobLoots;
}
