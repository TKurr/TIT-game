#include "Units/Mobs/Basic/Skeleton.hpp"

Skeleton::Skeleton(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BasicMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.25f)
{
    int totalDamage = this->getAttack() + this->getStats().getStrength();
    Skill boneShard("BSH", "Bone Shard", 14, 0, totalDamage, 1.0, false, false);
    Effect *reduceDefense = new ModifyDefenseEffect("Brittle Effect", "Reduce Defense", 1, false, true, -0.1); // reduce 10% defense
    boneShard.addEffect(reduceDefense);
    this->skills.push_back(boneShard);
}

Skeleton::Skeleton(const Skeleton &other) : BasicMob(other)
{
    // sama
}

Skeleton &Skeleton::operator=(const Skeleton &other)
{
    BasicMob::operator=(other);
    return *this;
}

Skeleton::~Skeleton()
{
    // kosong;
}

std::string Skeleton::getType()
{
    return "Skeleton";
}