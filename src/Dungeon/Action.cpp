#include "Dungeon/Action.hpp"
#include "Units/Mobs/Mob.hpp"
#include "Units/Characters/Character.hpp"

//========================== Action =================================

// Constructor
Action::Action(Unit *Attacker)
{
    this->Attacker = Attacker;
}

// Destructor
Action::~Action()
{
}

void Action::resetAction()
{
    this->Attacker = nullptr;
}

//========================== PotionAction =================================

// Constructor
PotionAction::PotionAction(Unit *Attacker, Potion potion) : Action(Attacker), potion_to_use(potion)
{
}

// Destructor
PotionAction::~PotionAction()
{
    // sama
}

void PotionAction::process(Unit *target, Dialog &dialog)
{
    std::cout << "test";

    Character *character = dynamic_cast<Character *>(Attacker);
    if (character == nullptr)
    {
        return;
    }
    character->UsePotion(target, potion_to_use, dialog);
}

Potion PotionAction::getPotionToUse()
{

    return potion_to_use;
}

//========================== SkillAction =================================

SkillAction::SkillAction(Unit *Attacker, Skill skill) : Action(Attacker), skill_to_use(skill)
{
}

SkillAction::~SkillAction()
{
}

void SkillAction::process(Unit *target, Dialog &dialog)
{
    std::cout << "test";
    Attacker->UseSkill(target, skill_to_use, dialog);
}

Skill SkillAction::getSkillToUse()
{
    return skill_to_use;
}

//========================== AttackAction =================================

AttackAction::AttackAction(Unit *Attacker) : Action(Attacker)
{
}

AttackAction::~AttackAction()
{
}

void AttackAction::process(Unit *target, Dialog &dialog)
{
    std::cout << "test";
    Attacker->Attack(target, dialog);
}