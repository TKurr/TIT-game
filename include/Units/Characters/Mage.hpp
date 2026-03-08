#pragma once

#include "Character.hpp"
#include <iostream>
#include <string>

class Mage : public Character
{
private:
    int extraMana;

public:
    // Constructor
    Mage(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, int extraMana);

    // Destructor
    ~Mage();

    // Action
    // attack -> setiap attack menambahkan mana sebesar extraMana
    // useSkill -> mengurangi mana cost dan menambahkan magic damage berdasarkan intelligence
    // levelUp-> menambahkan semua stat, namun intelligence paling besar

    // Action
    void Attack(Unit *, Dialog &dialog) override;
    void UseSkill(Unit *, Skill, Dialog &dialog) override;
    int levelUp(Dialog &dialog) override;

    // Reset

    int getExtraMana();
};
