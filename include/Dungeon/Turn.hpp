#pragma once
#include <vector>
#include "Units/Unit.hpp"
#include "Dungeon/Action.hpp"
#include <deque>
#include "utils/Dialog.hpp"

class chamber;

enum class TurnState
{
    Pending,
    Ready,
    Executed
};

class Turn
{
private:
    Unit *actor;
    Action *action;
    std::vector<Unit *> enemies;
    std::vector<Unit *> actualTargets;
    std::vector<Unit *> teammates;
    TurnState state;
    std::deque<Unit *> *order;
    Dialog &dialog;

public:
    // Constructor / Destructor
    Turn(Unit *actor, std::vector<Unit *> targets, std::vector<Unit *> teammates, std::deque<Unit *> *order, Dialog &dialog);
    ~Turn();

    // Battle field method
    bool checkMyActiveEffects();

    void chooseAttack();

    void chooseSkill(Skill skill);

    void choosePotion(Potion *potion);

    // void updateEffects();

    // Accessors
    Unit *getActor() const;
    Action *getAction() const;
    std::vector<Unit *> getEnemies() const;
    std::vector<Unit *> getTargets() const;

    TurnState getState() const;

    void execute();

    void setTarget(std::vector<Unit *> target);
    void setTarget(Unit *target);

    bool isPlayerTurn() const;

    void resetTurn();
};