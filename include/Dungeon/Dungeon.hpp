#pragma once
#include <iostream>
#include <queue>
#include "Chamber.hpp"
#include "Units/Characters/Character.hpp"
class Database;

enum class DungeonState
{
    Waiting,
    InChamber,
    Cleared,
    Failed
};

class Dungeon
{
protected:
    std::string rank;
    int minLevel;
    int minLevelMob;
    int maxLevelMob;
    int entryCost;
    float scalingFactor = 1.0f;
    bool isDoubleDungeon;
    float doubleDungeonChance;
    std::vector<Item *> loots;
    std::vector<Chamber *> chambers;
    Character *player = nullptr;

    DungeonState currentState = DungeonState::Waiting;
    int currentChamberIdx = 0;

public:
    Dungeon(int minLevel, int minLevelMob, int maxLevelMob, int entryCost, float doubleDungeonChance, const std::vector<Chamber *> &chambers)
        : minLevel(minLevel),
          minLevelMob(minLevelMob),
          maxLevelMob(maxLevelMob),
          entryCost(entryCost),
          doubleDungeonChance(doubleDungeonChance),
          chambers(chambers)
    {
        this->loots = {};
    }

    virtual void reset();

    void enter(Character *player);
    void update(Database &database);

    virtual void generateChambers() = 0;
    void goToNextChamber();
    Chamber *getCurrentChamber();

    DungeonState getState()
    {
        return currentState;
    }

    virtual ~Dungeon();

    friend class Chamber;
};

class DungeonE : public Dungeon
{
public:
    DungeonE() : Dungeon(0, 0, 10, 0, 0.05f, std::vector<Chamber *>())
    {
        this->scalingFactor = 1.f;
        generateChambers();
    }

    void generateChambers() override
    {
        int numChambers = 1;
        for (int i = 0; i < numChambers; i++)
        {
            chambers.push_back(new Chamber(false, nullptr, 1, 3, numChambers, scalingFactor, isDoubleDungeon, &loots));
        }
    }
};

class DungeonD : public Dungeon
{
public:
    DungeonD() : Dungeon(10, 0, 25, 0, 0.10f, std::vector<Chamber *>())
    {
        this->scalingFactor = 1.5;
        generateChambers();
    }

    void generateChambers() override
    {
        int numChambers = 2;
        for (int i = 0; i < numChambers; i++)
        {
            // bool isBoss = (i == numChambers - 1);
            int mobAmount = 2 + i; // for example: 2, 3, 4 mobs
            chambers.push_back(new Chamber(false, nullptr, 3, 5, mobAmount, scalingFactor, isDoubleDungeon, &loots));
        }
    }
};

class DungeonC : public Dungeon
{
public:
    DungeonC() : Dungeon(20, 10, 35, 150, 0.15f, std::vector<Chamber *>())
    {
        this->scalingFactor = 2.f;
        generateChambers();
    }

    void generateChambers() override
    {
        int numChambers = 3;
        for (int i = 0; i < numChambers; i++)
        {
            bool isBoss = (i == numChambers - 1);
            int mobAmount = 2 + i; // for example: 2, 3, 4 mobs
            chambers.push_back(new Chamber(isBoss, nullptr, 3, 5, mobAmount, scalingFactor, isDoubleDungeon, &loots));
        }
    }
};

class DungeonB : public Dungeon
{
public:
    DungeonB() : Dungeon(25, 20, 50, 300, 0.20f, std::vector<Chamber *>())
    {
        this->scalingFactor = 3.f;
        generateChambers();
    }

    void generateChambers() override
    {
        int numChambers = 4;
        for (int i = 0; i < numChambers; i++)
        {
            bool isBoss = (i == numChambers - 1);
            int mobAmount = 2 + i; // for example: 2, 3, 4 mobs
            chambers.push_back(new Chamber(isBoss, nullptr, 3, 5, mobAmount, scalingFactor, isDoubleDungeon, &loots));
        }
    }
};

class DungeonA : public Dungeon
{
public:
    DungeonA() : Dungeon(25, 30, 70, 500, 0.25f, std::vector<Chamber *>())
    {
        this->scalingFactor = 4.f;
        generateChambers();
    }
    void generateChambers() override
    {
        int numChambers = 5;
        for (int i = 0; i < numChambers; i++)
        {
            bool isBoss = (i == numChambers - 1);
            int mobAmount = 2 + i; // for example: 2, 3, 4 mobs
            chambers.push_back(new Chamber(isBoss, nullptr, 3, 5, mobAmount, scalingFactor, isDoubleDungeon, &loots));
        }
    }
};

class DungeonS : public Dungeon
{
public:
    DungeonS() : Dungeon(50, 50, 100, 1000, 0.30f, std::vector<Chamber *>())
    {
        this->scalingFactor = 5.f;
        generateChambers();
    }

    void generateChambers() override
    {
        int numChambers = 6;
        for (int i = 0; i < numChambers; i++)
        {
            bool isBoss = (i == numChambers - 1);
            int mobAmount = 2 + i; // for example: 2, 3, 4 mobs
            chambers.push_back(new Chamber(isBoss, nullptr, 3, 5, mobAmount, scalingFactor, isDoubleDungeon, &loots));
        }
    }
};

class DungeonSpecial : public Dungeon
{
public:
    DungeonSpecial() : Dungeon(0, 0, 200, 0, 0.50f, std::vector<Chamber *>())
    {
        generateChambers();
    }

    void generateChambers() override
    {
        int numChambers = 100;
        for (int i = 0; i < numChambers; i++)
        {
            bool isBoss = (i == numChambers - 1);
            chambers.push_back(new Chamber(isBoss, nullptr, 7, 9, numChambers, scalingFactor, isDoubleDungeon, &loots, true));
        }
    }
};
