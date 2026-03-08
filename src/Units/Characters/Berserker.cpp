#include "Units/Characters/Berserker.hpp"
#include <iostream>

Berserker::Berserker(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, float rageMultiplier)
    : Character(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, attackDamage, skillTree, exp, maxExp, items, mastery),
      rageMultiplier(rageMultiplier)
{
}

Berserker::~Berserker()
{
}

void Berserker::Attack(Unit *target, Dialog &dialog)
{
    Character::Attack(target, dialog); // Use base attack logic first

    rageMultiplier += 0.1f;
    dialog.push(name + "'s rage builds up! (x" + std::to_string(rageMultiplier) + ")");
}

void Berserker::UseSkill(Unit *target, Skill skill, Dialog &dialog)
{
    Character::UseSkill(target, skill, dialog); // Use base skill logic

    rageMultiplier += 0.1f;
    dialog.push(name + "'s rage surges from using a skill! (x" + std::to_string(rageMultiplier) + ")");
}

int Berserker::levelUp(Dialog &dialog)
{
    int levelsGained = Character::levelUp(dialog);

    if (levelsGained > 0)
    {
        int oldStrength = this->getStats().getBaseStrength();
        stats.setBaseStrength(oldStrength + 3); // Extra strength
        dialog.push(name + " gained an extra +3 Strength as a Berserker!");
    }
    return levelsGained;
}

void Berserker::reset(Dialog &dialog)
{
    Character::reset(dialog); // Base cleanup

    rageMultiplier = 1.0f;
    dialog.push(name + "'s rage resets to calm after battle.");
}

float Berserker::getRageMultiplier()
{
    return rageMultiplier;
}
