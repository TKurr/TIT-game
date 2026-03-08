#include "Units/Characters/Fighter.hpp"
#include <iostream>
#include <cstdlib>

Fighter::Fighter(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, float blockChance)
    : Character(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, attackDamage, skillTree, exp, maxExp, items, mastery),
      blockChance(blockChance)
{
}

Fighter::~Fighter()
{
}

void Fighter::takeDamage(int dmg, Dialog &dialog)
{
    // dialog.push("[DEBUG] Incoming raw damage: " + std::to_string(dmg));

    if (Random::RandomBool(this->blockChance))
    {
        // dialog.push("[DEBUG] Block succeeded. Block chance: " + std::to_string(blockChance));
        dialog.push(name + " blocked the attack!");
        return;
    }

    float defense = this->stats.getDefense();
    float reduction = defense / 100.0f;
    // dialog.push("[DEBUG] Defense stat: " + std::to_string(defense));
    // dialog.push("[DEBUG] Damage reduction factor: " + std::to_string(reduction));

    int mitigated = std::max(0, int(dmg * (1.0f - reduction)));
    mitigated = std::max(1, mitigated); // Double clamp, may be redundant
    // dialog.push("[DEBUG] Damage after reduction: " + std::to_string(mitigated));
    // dialog.push("[DEBUG] Current HP before damage: " + std::to_string(currentHealth));

    this->currentHealth -= mitigated;

    dialog.push(name + " took " + std::to_string(mitigated) + " damage.");

    if (this->currentHealth < 0)
    {
        this->currentHealth = 0;
        dialog.push(name + " has died.");
    }

    // dialog.push("[DEBUG] Current HP after damage: " + std::to_string(currentHealth));
}

void Fighter::UseSkill(Unit *target, Skill skill, Dialog &dialog)
{
    Character::UseSkill(target, skill, dialog);

    int healAmount = this->stats.getStrength();
    this->heal(healAmount, dialog);
    dialog.push(name + " restored " + std::to_string(healAmount) + " HP from strength!");
}

int Fighter::levelUp(Dialog &dialog)
{
    int levelsGained = Character::levelUp(dialog);

    if (levelsGained > 0)
    {

        int oldStrength = this->stats.getBaseStrength();
        this->stats.setBaseStrength(oldStrength + 3);
        dialog.push(name + " gained an extra +3 Strength from warrior's resolve!");
    }
    return levelsGained;
}

float Fighter::getBlockChance()
{
    return blockChance;
}
