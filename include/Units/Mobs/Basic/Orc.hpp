#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class Orc : public BasicMob
{
public:
    // Constructor
    Orc(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    Orc(const Orc &);
    Orc &operator=(const Orc &);

    // Destructor
    ~Orc();
    // get Type
    std::string getType() override;
};