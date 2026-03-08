#include "Units/Mobs/Basic/Slime.hpp"

Slime::Slime(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BasicMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.2f)
{
    int damageTotal = this->getAttack() + this->getStats().getIntelligence();
    Skill acidicCorrosion("ACR", "Acidic Corrosion", 14, 0, 0, 1.0, false, false);
    Effect *corrosion = new CorrosionEffect("Acidic Corrosion Effect", "Corrossion effect for 3 turn", 3, false, true, 0.07);
    this->skills.push_back(acidicCorrosion);
}

Slime::Slime(const Slime &other) : BasicMob(other)
{
    // sama
}

Slime &Slime::operator=(const Slime &other)
{
    BasicMob::operator=(other);
    return *this;
}

Slime::~Slime()
{
    // kosong;
}

std::string Slime::getType()
{
    return "Slime";
}