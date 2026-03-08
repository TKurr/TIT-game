#include "Units/Characters/Assassin.hpp"
#include <iostream>

Assassin::Assassin(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery)
    : Character(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, attackDamage, skillTree, exp, maxExp, items, mastery)
{
}

void Assassin::Attack(Unit *target, Dialog &dialog)
{
    if (target == nullptr)
    {
        dialog.push(name + " didn't hit anyone.");
        return;
    }

    float bonusCritRate = 0.10f; // +10% crit chance
    float finalCritRate = this->getCritRate() + bonusCritRate;

    Unit *tempTarget = target;
    bool hasReflect = false;

    for (Effect *e : target->getActiveEffects())
    {
        if (e->getType() == "reflect")
        {
            hasReflect = true;
            break;
        }
    }

    if (hasReflect)
    {
        dialog.push(target->getName() + " reflected the attack!");
        tempTarget = this;

        for (Effect *ae : this->getActiveEffects())
        {
            if (ae->getType() == "immunity")
            {
                dialog.push(name + " is immune to reflection!");
                return;
            }
        }
    }
    else
    {
        for (Effect *e : target->getActiveEffects())
        {
            std::string type = e->getType();

            if (type == "sleep")
            {
                target->removeEffect(e, dialog);
                dialog.push(target->getName() + " was woken up!");
            }
            else if (type == "immunity")
            {
                dialog.push(target->getName() + " is immune to attacks!");
                return;
            }
        }
    }

    bool isCrit = Random::RandomBool(finalCritRate / 100);
    int totalDamage = this->getAttack() + this->getStats().getStrength();
    totalDamage = (isCrit) ? totalDamage * (1 + this->getCritDamage()) : totalDamage;

    dialog.push(name + " attacks " + tempTarget->getName() + (isCrit ? " with a boosted critical hit!" : "."));
    tempTarget->takeDamage(totalDamage, dialog);

    for (Effect *e : this->getActiveEffects())
    {
        if (e->getType() == "HealthStolen")
        {
            HealthStolenEffect *stealEffect = dynamic_cast<HealthStolenEffect *>(e);
            stealEffect->steal(this, tempTarget, dialog);
        }
    }
}

Assassin::~Assassin()
{
}

void Assassin::takeDamage(int dmg, Dialog &dialog)
{
    float missChance = this->getStats().getAgility() / 100.0f;
    if (Random::RandomBool(missChance))
    {
        dialog.push(name + " evaded the attack!");
        return;
    }

    float reduction = this->stats.getDefense() / 100.0f;
    int mitigated = std::max(0, int(dmg * (1.0f - reduction)));
    mitigated = std::max(0, mitigated);
    this->currentHealth -= mitigated;

    dialog.push(name + " took " + std::to_string(mitigated) + " damage.");

    if (this->currentHealth < 0)
    {
        this->currentHealth = 0;
        dialog.push(name + " has died.");
    }
}

int Assassin::levelUp(Dialog &dialog)
{
    int levelsGained = Character::levelUp(dialog);
    if (levelsGained > 0)
    {
        int oldAgility = this->getStats().getBaseAgility();
        this->getStats().setBaseAgility(oldAgility + 3);

        dialog.push(name + " gained an extra +3 Agility as an Assassin!");
    }
    return levelsGained;
}