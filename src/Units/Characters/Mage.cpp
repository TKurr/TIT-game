#include "Units/Characters/Mage.hpp"
#include <iostream>

Mage::Mage(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, int extraMana)
    : Character(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, attackDamage, skillTree, exp, maxExp, items, mastery),
      extraMana(extraMana)
{
}

Mage::~Mage()
{
}

void Mage::Attack(Unit *target, Dialog &dialog)
{
    Character::Attack(target, dialog);

    this->currentMana += this->extraMana;
    dialog.push(name + " recovered " + std::to_string(this->extraMana) + " mana from magical focus!");
}

void Mage::UseSkill(Unit *target, Skill skill, Dialog &dialog)
{
    bool isSelf = skill.getIsSelf();

    this->currentMana -= skill.getManaCost();
    dialog.push(name + " used " + skill.getName() + ", costing " + std::to_string(skill.getManaCost()) + " MP. Remaining MP: " + std::to_string(this->currentMana));

    if (isSelf)
    {
        dialog.push(name + " used " + skill.getName() + " on self.");
        for (Effect *e : skill.getEffects())
        {
            e->apply(this, dialog);
            this->addActiveEffect(e->clone(), dialog);
        }
        return;
    }

    if (target == nullptr)
    {
        dialog.push(name + " didn't hit anyone.");
        return;
    }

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
        dialog.push(target->getName() + " reflected the skill!");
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
                dialog.push(target->getName() + " is immune to skills!");
                return;
            }
        }
    }

    bool isCrit = Random::RandomBool(this->getCritRate() / 100);
    int totalDamage = skill.getDamage() + this->getAttack() + this->getStats().getStrength() + this->getStats().getIntelligence();
    totalDamage = (isCrit) ? totalDamage * (1 + this->getCritDamage()) : totalDamage;

    int reducedManaCost = std::max(0, skill.getManaCost() - this->getStats().getIntelligence());

    dialog.push(name + " used " + skill.getName() + " on " + tempTarget->getName() + (isCrit ? " with a critical hit!" : "."));
    tempTarget->takeDamage(totalDamage, dialog);

    if (Random::RandomBool(skill.getEffectChance()))
    {
        dialog.push("The skill applied additional effects!");
        for (Effect *e : skill.getEffects())
        {
            tempTarget->addActiveEffect(e, dialog);
            e->apply(tempTarget, dialog);
        }
    }
}

int Mage::levelUp(Dialog &dialog)
{
    int levelsGained = Character::levelUp(dialog);

    if (levelsGained > 0)
    {
        int oldInt = this->stats.getBaseIntelligence();
        this->stats.setBaseIntelligence(oldInt + 3);
        dialog.push(name + " gained an extra +3 Intelligence from arcane mastery!");
    }
    return levelsGained;
}

int Mage::getExtraMana()
{
    return extraMana;
}