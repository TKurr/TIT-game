#include "Units/Characters/Character.hpp"

//=============================== Constructor =================================

Character::Character(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery) : Unit(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, attackDamage)
{
    this->exp = exp;
    this->maxExp = maxExp;
    this->items = items;
    this->mastery = mastery;
    this->skillTree = skillTree;
    this->skills = skillTree->getCurrentSkills();
    this->backpack = Backpack();
}

//=============================== Destructor =================================

Character::~Character()
{
    delete this->skillTree;
}

//=========================== Setter =====================================

void Character::setExp(int exp)
{
    this->exp = exp;
}

void Character::setMaxExp(int maxExp)
{
    this->maxExp = maxExp;
}

void Character::setEquippedItems(EquippedItems items)
{
    this->items = items;
}

void Character::setMastery(int mastery)
{
    this->mastery = mastery;
}

void Character::setSkillTree(SkillTree *skillTree)
{
    this->skillTree = skillTree;
}

//=========================== Getter =====================================

int Character::getExp() const
{
    return this->exp;
}

int Character::getMaxExp() const
{
    return this->maxExp;
}

EquippedItems Character::getEquippedItems() const
{
    return this->items;
}

EquippedItems &Character::getEquippedItemsRef()
{
    return items;
}

int Character::getMastery() const
{
    return this->mastery;
}

int Character::getAdditionalAttack() const
{
    return additionalAttack;
}

SkillTree *Character::getSkillTree() const
{
    return this->skillTree;
}

// Other Method
int Character::levelUp(Dialog &dialog)
{
    int level_increase = 0;
    while (this->exp >= this->maxExp)
    {
        level_increase++;
        this->exp -= this->maxExp;
        this->maxExp += this->level * 15; //<<UBAH>>
    }

    if (level_increase > 0)
    {
        this->level += level_increase;
        this->adjustAttributeByLevel(level_increase);
        this->stats.adjustStatsByLevel(level_increase);
        dialog.push(name + " leveled up by " + std::to_string(level_increase) + " levels!");
    }
    return level_increase;
}

std::string Character::getType()
{
    return "Character";
}

// Reset
void Character::reset(Dialog &dialog)
{
    Unit::reset(dialog);
}

void Character::UsePotion(Unit *target, Potion potion, Dialog &dialog)
{
    Unit *tempTarget = target;
    bool hasReflect = false;

    // Check if target has Reflect effect
    for (Effect *e : target->getActiveEffects())
    {
        if (e->getType() == "Reflect")
        {
            hasReflect = true;
            dialog.push(target->getName() + " reflected the potion!");
            break;
        }
    }

    // Check if reflected back to self and immune
    if (hasReflect)
    {
        tempTarget = this;

        for (Effect *ae : this->getActiveEffects())
        {
            if (ae->getType() == "Immunity")
            {
                dialog.push(this->getName() + " is immune to potion effects!");
                return;
            }
        }
    }
    else
    {
        // Check for Immunity or remove Sleep from target
        for (Effect *e : target->getActiveEffects())
        {
            std::string type = e->getType();

            if (type == "sleep")
            {
                target->removeEffect(e, dialog);
                dialog.push(target->getName() + " woke up!");
            }
            else if (type == "Immunity")
            {
                dialog.push(target->getName() + " is immune to potion effects!");
                return;
            }
        }
    }

    backpack.removeItem(potion.getId(), 1);
    dialog.push(this->getName() + " used " + potion.getName() + " on " + tempTarget->getName() + ".");
    potion.applyEffects(tempTarget, dialog);
}

void Character::setBackpack(Backpack newBackpack)
{
    backpack = newBackpack;
}

Backpack Character::getBackpack()
{
    return backpack;
}

Backpack &Character::getBackpackRef()
{
    return backpack;
}

void Character::gainExp(int amount, Dialog &dialog)
{
    this->exp += amount;
    dialog.push(name + " gained " + std::to_string(amount) + " EXP.");
    int levelGained = this->levelUp(dialog);
}

void Character::gainGold(int amount, Dialog &dialog)
{
    backpack.addGold(amount);
    dialog.push(name + " received " + std::to_string(amount) + " gold.");
}

void Character::gainDrops(std::vector<Item *> items, Dialog &dialog)
{
    for (auto item : items)
    {
        backpack.addItem(item, 1);
        dialog.push(name + " obtained " + item->getName() + ".");
    }
}

void Character::lostExp(int amount, Dialog &dialog)
{
    int oldExp = exp;
    exp = std::max(0, exp - amount);
    int lost = oldExp - exp;
    dialog.push(name + " lost " + std::to_string(lost) + " EXP.");
}

void Character::lostGold(int amount, Dialog &dialog)
{
    int oldGold = backpack.getGold();
    int toLose = std::min(oldGold, amount);

    backpack.removeGold(toLose);
    dialog.push(name + " lost " + std::to_string(toLose) + " Gold.");
}