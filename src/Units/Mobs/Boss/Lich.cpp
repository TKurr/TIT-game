#include "Units/Mobs/Boss/Lich.hpp"

Lich::Lich(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BossMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.2f)
{
    int totalDamage = (this->getAttack() + this->getStats().getIntelligence());
    Skill witheringTouch("WTC", "Withering Touch", 20, 0, totalDamage, 1.0, false, false);
    float attackReduction = -static_cast<float>(totalDamage) * 0.1f;
    Effect *reduceAttack = new DamageBoost("Withering Touch Effect", "reduce damage 4 turns", 4, false, false, attackReduction);
    float manaReduction = -static_cast<float>(totalDamage) * 0.05f;
    Effect *reduceMana = new ManaBoostEffect("Withering Touch Effect", "Reduce mana for 4 turns", 4, false, false, manaReduction);
    witheringTouch.addEffect(reduceAttack);
    witheringTouch.addEffect(reduceMana);
    // push back to unit
    this->skills.push_back(witheringTouch);
    this->adjustAttributeByLevel(level);
    this->stats.adjustStatsByLevel(level);
}

Lich::~Lich()
{
    // kosong;
}

std::string Lich::getType()
{
    return "Lich";
}