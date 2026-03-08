#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class Lich : public BossMob
{
public:
    // Constructor
    Lich(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);

    // Destructor
    ~Lich();

    // Action

    // Get Type
    std::string getType() override;
};