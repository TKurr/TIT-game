#pragma once

#include "Units/Unit.hpp"
#include "CoreClasses/Skills/SkillTree.hpp"
#include "RandomUtil.hpp"
#include "utils/Dialog.hpp"
#include "Inventory/EquippedItems.hpp"
#include "Inventory/Backpack.hpp"

class Unit;
class Character : public Unit
{
protected:
    int exp;
    int maxExp;
    EquippedItems items;
    int mastery;
    SkillTree *skillTree;
    Backpack backpack;

public:
    // Constructor
    Character(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int gold, int mastery);
    Character(const Character &);
    Character &operator=(const Character &);

    // Constructor
    Character(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery);

    // Destructor
    ~Character();

    // Getter
    int getExp() const;
    int getMaxExp() const;
    EquippedItems getEquippedItems() const;
    EquippedItems &getEquippedItemsRef();

    int getAdditionalAttack() const;
    int getMastery() const;
    SkillTree *getSkillTree() const;
    void UsePotion(Unit *target, Potion potion, Dialog &dialog);
    void setBackpack(Backpack newBackpack);
    Backpack getBackpack();
    Backpack &getBackpackRef();

    // Setter
    void setExp(int);
    void setMaxExp(int);
    void setEquippedItems(EquippedItems);
    void setMastery(int);
    void setSkillTree(SkillTree *);

    // Reset
    void reset(Dialog &dialofg) override;

    // Other Method
    [[nodiscard]]
    virtual int levelUp(Dialog &dialog); // udah adjust stats juga
    virtual std::string getType() override;

    void gainExp(int amount, Dialog &dialog);
    void gainGold(int amount, Dialog &dialog);
    void lostExp(int amount, Dialog &dialog);
    void lostGold(int amount, Dialog &dialog);
    void gainDrops(std::vector<Item *> items, Dialog &dialog);
};