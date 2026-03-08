#pragma once

#include "Character.hpp"
#include <iostream>
#include <string>

class Assassin : public Character
{
public:
    // Constructor
    Assassin(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery);

    ~Assassin();
    void Attack(Unit *, Dialog &dialog) override;
    void takeDamage(int, Dialog &dialog) override;
    int levelUp(Dialog &dialog) override;

    // Reset
};
