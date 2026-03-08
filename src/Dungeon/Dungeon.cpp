#include "Dungeon/Dungeon.hpp"
#include "Database/Database.hpp"

void Dungeon::enter(Character *player)
{
    isDoubleDungeon = Random::RandomBool(doubleDungeonChance);
    if (isDoubleDungeon)
    {
        scalingFactor *= 2.0f;
    }

    this->player = player;

    if (chambers.empty())
    {
        std::cerr << "Dungeon has no chambers!\n";
        return;
    }

    currentChamberIdx = 0;

    chambers.at(currentChamberIdx)->replacePlayer(player);
    chambers.at(currentChamberIdx)->start();

    currentState = DungeonState::InChamber;
}

void Dungeon::update(Database &database)
{
    if (currentState != DungeonState::InChamber || !getCurrentChamber())
        return;

    getCurrentChamber()->update(database);

    if (getCurrentChamber()->playerLost())
    {
        currentState = DungeonState::Failed;
        return;
    }

    if (getCurrentChamber()->playerWon())
    {
        goToNextChamber();
    }
}

Dungeon::~Dungeon()
{
    for (auto chamber : chambers)
    {
        delete chamber;
    }
}

void Dungeon::reset()
{
    for (auto chamber : chambers)
    {
        chamber->reset();
    }

    loots.clear();
    currentState = DungeonState::Waiting;
    currentChamberIdx = -1;
    scalingFactor = 1.f; // or whatever the original value is

    generateChambers(); // <-- RECREATE CHAMBERS
}

Chamber *Dungeon::getCurrentChamber()
{
    if (currentChamberIdx >= 0)
    {
        return chambers.at(currentChamberIdx);
    }
    return nullptr;
}

void Dungeon::goToNextChamber()
{
    if (!chambers.empty())
    {
        if (getCurrentChamber() != nullptr)
        {
        }

        currentChamberIdx++;

        getCurrentChamber()->replacePlayer(player);
        currentState = DungeonState::InChamber;
    }
    else
    {
        currentState = DungeonState::Cleared;
        currentChamberIdx = -1;
    }
}