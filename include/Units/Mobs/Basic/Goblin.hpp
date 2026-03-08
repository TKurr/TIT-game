#pragma once

#include "Units/Mobs/Mob.hpp"
#include "CoreClasses/Skills/Skill.hpp"

class Goblin : public BasicMob
{
public:
    // Constructor
    Goblin(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    Goblin(const Goblin &);
    Goblin &operator=(const Goblin &);

    // Destructor
    ~Goblin();

    // get Type
    std::string getType() override;
};