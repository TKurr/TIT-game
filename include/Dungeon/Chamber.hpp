#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include "Turn.hpp"
#include "Units/Mobs/Mob.hpp"
#include "Units/Characters/Character.hpp"
#include "Units/Mobs/Boss/Ogre.hpp"
#include "Units/Mobs/Boss/DarkKnight.hpp"
#include "Units/Mobs/Boss/DemonLord.hpp"
#include "Units/Mobs/Boss/Lich.hpp"
#include "Units/Mobs/Basic/Slime.hpp"
#include "Units/Mobs/Basic/Goblin.hpp"
#include "Units/Mobs/Basic/Skeleton.hpp"
#include "Units/Mobs/Basic/Orc.hpp"
#include "CoreClasses/Stats/Stats.hpp"
#include "Turn.hpp"
#include "RandomUtil.hpp"
#include <memory>

class Database;
enum class ChamberState
{
    Waiting,
    InBattle,
    Cleared,
    Failed
};

class Chamber
{
private:
    std::vector<Unit *> mobs;
    bool isBoss;
    Unit *player;
    int totalTurns;

    int min;
    int max;
    int amount;
    float scalingFactor;
    bool doubleDungeon;
    std::unique_ptr<Turn> currentTurn;
    ChamberState currentState = ChamberState::Waiting;
    bool hasStarted = false;
    bool isSpecial;
    std::vector<Item *> *loots;

public:
    std::deque<Unit *> order;
    Dialog dialog;

    Chamber(bool isBoss, Unit *player, int minLevelMob, int maxLevelMob, int mobAmount, float scalingFactor, bool doubleDungeon, std::vector<Item *> *loots, bool isSpecial = false);
    ~Chamber();
    void reset();

    void replacePlayer(Character *p);
    void generateMob(int min, int max, int n);

    Unit *getPlayer()
    {
        return player;
    }

    std::vector<Unit *> getMobs()
    {
        return mobs;
    }

    bool isStarted() const { return hasStarted; }

    void start();
    void update(Database &database);

    bool playerWon() const;
    bool playerLost() const;
    ChamberState getState() const;

    std::unique_ptr<Turn> &getCurrentTurn();

    void finalRewarding();

    void buildInitiativeOrder();
};