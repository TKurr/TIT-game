#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class Slime : public BasicMob
{
public:
    // Constructor
    Slime(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    Slime(const Slime &);
    Slime &operator=(const Slime &);

    // Destructor
    ~Slime();

    // Action

    // get Type
    std::string getType() override;
};