#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class Ogre : public BossMob
{
public:
    // Constructor
    Ogre(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);

    // Destructor
    ~Ogre();

    // Action

    // Get Type
    std::string getType() override;
};