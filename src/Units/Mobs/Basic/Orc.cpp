#include "Units/Mobs/Basic/Orc.hpp"

Orc::Orc(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BasicMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.15f)
{
    int totalDamage = (this->getAttack() + this->getStats().getStrength()) * 1.5;
    Skill brutalStrike("BST", "Brutal Strike", 15, 0, totalDamage, 0.5, false, false);
    Effect *stunEffect = new StunEffect("Brutal Strike Effect", "Stun 1 turn", 1, false, false, 0);
    brutalStrike.addEffect(stunEffect);
    this->skills.push_back(brutalStrike);
}

Orc::Orc(const Orc &other) : BasicMob(other)
{
    // sama
}

Orc &Orc::operator=(const Orc &other)
{
    BasicMob::operator=(other);
    return *this;
}

Orc::~Orc()
{
    // kosong;
}

std::string Orc::getType()
{
    return "Orc";
}