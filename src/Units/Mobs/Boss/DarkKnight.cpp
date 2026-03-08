#include "Units/Mobs/Boss/DarkKnight.hpp"

DarkKnight::DarkKnight(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BossMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.35f)
{
    int totalDamage = (this->getBaseAttack() + this->getStats().getIntelligence()) * 2.5;
    // initialize skill & effect
    Skill soulSiphon("SSP", "Soul Siphon", 15, 0, totalDamage, 0.8, false, false);
    Effect *healthStolen = new HealthStolenEffect("Health Stolen Effect", "HP Stolen by opponent", 1, false, false, totalDamage * 0.03);
    soulSiphon.addEffect(healthStolen);
    // push back to unit
    this->skills.push_back(soulSiphon);
    this->adjustAttributeByLevel(level);
    this->stats.adjustStatsByLevel(level);
}

DarkKnight::~DarkKnight()
{
    // kosong;
}

std::string DarkKnight::getType()
{
    return "Dark_Knight";
}