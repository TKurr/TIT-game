#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class DemonLord : public BossMob
{
public:
    // Constructor
    DemonLord(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);

    // Destructor
    ~DemonLord();

    // Action

    // Get Type
    std::string getType() override;
};