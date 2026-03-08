#include "Units/Mobs/Boss/Ogre.hpp"

Ogre::Ogre(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : BossMob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, 0.3f)
{
    int totalDamage = (this->getAttack() + this->getStats().getStrength()) * 2.5;
    Skill pulverise("PLZ", "Pulverize", 25, 0, totalDamage, 0.9, false, false);
    Effect *pulveriseEffect = new StunEffect("Pulverised Effect", "Chance to get Stunned", 1, false, false, 0);
    pulverise.addEffect(pulveriseEffect);
    // push back to unit
    this->skills.push_back(pulverise);
    this->adjustAttributeByLevel(level);
    this->stats.adjustStatsByLevel(level);
}

Ogre::~Ogre()
{
    // kosong;
}

std::string Ogre::getType()
{
    return "Ogre";
}