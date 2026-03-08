#include "Units/Mobs/Boss/DemonLord.hpp"

DemonLord::DemonLord(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BossMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.15f)
{
    int totalDamage = 0;
    Skill infernalCurse("INC", "Infernal Curse", 25, 0, totalDamage, 1.0, false, false);
    Effect *reduceDefence = new ModifyDefenseEffect("Infernal Defense Curse", "Reduce defence for 5 turn", 5, false, true, -0.05);
    Effect *reduceAttack = new DamageBoost("Infernal Attack Curse", "Reduce attack for 5 turn", 5, false, true, -0.05);
    infernalCurse.addEffect(reduceAttack);
    infernalCurse.addEffect(reduceDefence);
    this->adjustAttributeByLevel(level);
    this->stats.adjustStatsByLevel(level);
    // push back to unit
    this->skills.push_back(infernalCurse);
}

DemonLord::~DemonLord()
{
    // kosong;
}

std::string DemonLord::getType()
{
    return "Demon_Lord";
}