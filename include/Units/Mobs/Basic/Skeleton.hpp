#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class Skeleton : public BasicMob
{
public:
    // Constructor
    Skeleton(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    Skeleton(const Skeleton &);
    Skeleton &operator=(const Skeleton &);

    // Destructor
    ~Skeleton();

    // Action

    // get Type
    std::string getType() override;
};