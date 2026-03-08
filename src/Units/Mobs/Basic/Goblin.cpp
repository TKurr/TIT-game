#include "Units/Mobs/Basic/Goblin.hpp"

Goblin::Goblin(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BasicMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.2f)
{
    int totalDamage = (this->getAttack() + this->getStats().getStrength()) * 2;
    Skill sneakyStab("SST", "Sneaky Stab", 10, 0, totalDamage, 0.f, false, false);
    this->skills.push_back(sneakyStab);
}

Goblin::Goblin(const Goblin &other) : BasicMob(other)
{
    // sama
}

Goblin &Goblin::operator=(const Goblin &other)
{
    BasicMob::operator=(other);
    return *this;
}

Goblin::~Goblin()
{
    // kosong;
}

std::string Goblin::getType()
{
    return "Goblin";
}