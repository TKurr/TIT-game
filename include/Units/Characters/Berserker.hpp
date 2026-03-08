#pragma once

#include "Character.hpp"
#include <iostream>
#include <string>

class Berserker : public Character
{
private:
    float rageMultiplier;

public:
    // Constructor
    Berserker(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, float rageMultiplier);

    // Destructor
    ~Berserker();

    // Action
    // attack -> menambahkan multiplier
    // useSkill -> menambahkan multiplier
    // levelUp -> menambahkan semua stat,

    // Action
    void Attack(Unit *, Dialog &dialog) override;
    void UseSkill(Unit *, Skill, Dialog &dialog) override;
    int levelUp(Dialog &dialog) override;
    void reset(Dialog &dialog) override;

    float getRageMultiplier();
};
