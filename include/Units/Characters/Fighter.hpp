#pragma once

#include "Character.hpp"
#include <iostream>
#include <string>

class Fighter : public Character
{
private:
    float blockChance;

public:
    // Constructor
    Fighter(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, float rageMultiplier);

    // Destructor
    ~Fighter();

    // Action
    // takeDamage -> ada blockChance terhadap attack yang masuk
    // useSkill -> menambahkan nyawa berdasarkan strength
    // levelUp -> menambahkan semua stat, namun strength paling besar

    // Action

    float getBlockChance();

    void takeDamage(int, Dialog &dialog) override;
    void UseSkill(Unit *, Skill, Dialog &dialog) override;
    int levelUp(Dialog &dialog) override;

    // Reset
};
