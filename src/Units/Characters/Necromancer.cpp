#include "Units/Characters/Necromancer.hpp"
#include <iostream>
#include <cstdlib>

Necromancer::Necromancer(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, int summon, float summonChance)
    : Character(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, attackDamage, skillTree, exp, maxExp, items, mastery),
      summon(summon),
      summonChance(summonChance)
{
}

Necromancer::~Necromancer()
{
}

float Necromancer::getSummonChance()
{
    return summonChance;
}

void Necromancer::addAdditionalSummonChance(float additionalSummonChance)
{
    AdditionalSummonChance += additionalSummonChance;
}

void Necromancer::subAdditionalSummonChance(float additionalSummonChance)
{
    AdditionalSummonChance -= additionalSummonChance;
}

int Necromancer::getSummon()
{
    return summon;
}

void Necromancer::Attack(Unit *target, Dialog &dialog)
{
    Character::Attack(target, dialog);
    if (this->summon > 0)
    {
        int summonDamage = this->summon * this->stats.getIntelligence();
        dialog.push(name + "'s summons attack " + target->getName() + " for " + std::to_string(summonDamage) + " damage!");
        target->takeDamage(summonDamage, dialog);
    }
    if (Random::RandomBool(this->summonChance))
    {
        this->summon++;
        dialog.push(name + " summoned a minion! Total summons: " + std::to_string(this->summon));
    }
}

void Necromancer::UseSkill(Unit *target, Skill skill, Dialog &dialog)
{
    Character::UseSkill(target, skill, dialog);
    bool isSelf = skill.getIsSelf();

    if (!isSelf)
    {
        int lifeSteal = this->stats.getIntelligence();
        this->heal(lifeSteal, dialog);
        dialog.push(name + " lifestealed " + std::to_string(lifeSteal) + " HP from dark magic!");
        return;
    }
}

int Necromancer::levelUp(Dialog &dialog)
{
    int levelsGained = Character::levelUp(dialog);

    if (levelsGained > 0)
    {
        int oldInt = this->stats.getBaseIntelligence();
        this->stats.setBaseIntelligence(oldInt + 3);
        dialog.push(name + " gained an extra +3 Intelligence from necrotic knowledge!");
    }
    return levelsGained;
}

void Necromancer::reset(Dialog &dialog)
{
    Character::reset(dialog);
    this->summon = 0;
    dialog.push(name + "'s undead army dissipates after battle.");
}
