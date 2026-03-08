// Action.hpp
#pragma once

#include "Units/Unit.hpp"
#include "CoreClasses/Items/Potion.hpp"
#include "CoreClasses/Skills/Skill.hpp"
#include <vector>
#include <string>

class Character;
class Mob;

class Action
{
protected:
    Unit *Attacker;

public:
    Action(Unit *Attacker);
    virtual ~Action();

    /// Perform the action on target, emitting dialog
    virtual void process(Unit *target, Dialog &dialog) = 0;

    /// Type string: "Attack", "Skill", or "Potion"
    virtual std::string getActionType() = 0;

    /// Name of the item used (skill or potion), or "" if none
    virtual std::string getUsedItemName() { return ""; }

    /// Reset any per‐turn state if needed
    void resetAction();
};

//========================== Potion Action =================================

class PotionAction : public Action
{
private:
    Potion potion_to_use;

public:
    PotionAction(Unit *Attacker, Potion potion_to_use);
    ~PotionAction() override;

    /// which potion?
    Potion getPotionToUse();

    void process(Unit *target, Dialog &dialog) override;

    std::string getActionType() override { return "Potion"; }
    std::string getUsedItemName() override { return potion_to_use.getName(); }
};

//========================== Skill Action =================================

class SkillAction : public Action
{
private:
    Skill skill_to_use;

public:
    SkillAction(Unit *Attacker, Skill skill_to_use);
    ~SkillAction() override;

    /// which skill?
    Skill getSkillToUse();

    void process(Unit *target, Dialog &dialog) override;

    std::string getActionType() override { return "Skill"; }
    std::string getUsedItemName() override { return skill_to_use.getName(); }
};

//========================== Attack Action =================================

class AttackAction : public Action
{
public:
    AttackAction(Unit *Attacker);
    ~AttackAction() override;

    void process(Unit *target, Dialog &dialog) override;

    std::string getActionType() override { return "Attack"; }
    // getUsedItemName() stays the default "", since attacks use no item
};
