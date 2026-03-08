#include "Dungeon/Chamber.hpp"
#include "Units/Mobs/Basic/Goblin.hpp"
#include "Units/Mobs/Basic/Orc.hpp"
#include "Units/Mobs/Basic/Skeleton.hpp"
#include "Units/Mobs/Basic/Slime.hpp"

#include "Units/Mobs/Boss/Ogre.hpp"
#include "Units/Mobs/Boss/DarkKnight.hpp"
#include "Units/Mobs/Boss/Lich.hpp"
#include "Units/Mobs/Boss/DemonLord.hpp"
#include <functional>

#include "Database/Database.hpp"

Chamber::Chamber(bool isBoss,
                 Unit *player,
                 int minLevelMob,
                 int maxLevelMob,
                 int mobAmount,
                 float scalingFactor,
                 bool doubleDungeon,
                 std::vector<Item *> *loots,
                 bool isSpecial) : isBoss(isBoss),
                                   player(player),
                                   min(minLevelMob),
                                   max(maxLevelMob),
                                   amount(mobAmount),
                                   totalTurns(0),
                                   scalingFactor(scalingFactor),
                                   doubleDungeon(doubleDungeon),
                                   loots(loots),
                                   isSpecial(isSpecial)
{
}

void Chamber::start()
{
    if (hasStarted)
        return;

    hasStarted = true;

    generateMob(min, max, amount);

    dialog.push("[NEW CHAMBER]");
    dialog.push("Enemies have appeared!");

    for (const auto &mob : mobs)
    {
        std::string line = "- " + mob->getType();
        dialog.push(line);
    }

    buildInitiativeOrder();
    currentState = ChamberState::InBattle;
}

void Chamber::update(Database &database)
{
    std::cout << "[UPDATE] Chamber update called. Current state: " << static_cast<int>(currentState) << std::endl;

    if (currentState != ChamberState::InBattle &&
        currentState != ChamberState::Waiting)
    {
        std::cout << "[UPDATE] Not in battle or waiting state. Skipping update.\n";
        return;
    }

    if (!currentTurn)
    {
        std::cout << "[TURN] No current turn. Checking order queue...\n";

        while (!order.empty() && order.front()->hasDied())
        {
            std::cout << "[ORDER] Removing dead unit from front of queue: " << order.front()->getName() << "\n";
            order.pop_front();
        }

        if (order.empty())
        {
            std::cout << "[ORDER] Order queue empty. Rebuilding initiative order.\n";
            buildInitiativeOrder();
            if (order.empty())
            {
                std::cout << "[ORDER] Still empty after rebuild. Ending update.\n";
                return;
            }
            totalTurns++;
        }

        Unit *actor = order.front();
        std::cout << "[TURN] Next actor: " << actor->getName() << std::endl;
        order.pop_front();

        std::vector<Unit *> allies = (actor == player) ? std::vector<Unit *>{player} : mobs;
        allies.erase(std::remove_if(allies.begin(), allies.end(),
                                    [&](Unit *u)
                                    { return u == actor || u->hasDied(); }),
                     allies.end());

        std::vector<Unit *> enemies = (actor == player) ? mobs : std::vector<Unit *>{player};
        enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                     [](Unit *u)
                                     { return u->hasDied(); }),
                      enemies.end());

        std::cout << "[TURN] Creating Turn object. Actor: " << actor->getName() << "\n";
        currentTurn = std::make_unique<Turn>(actor, enemies, allies, &order, dialog);

        if (actor != player)
        {
            Mob *mob = dynamic_cast<Mob *>(actor);
            if (!mob)
            {
                std::cout << "[TURN] Enemy is not a mob. Choosing basic attack.\n";
                currentTurn->chooseAttack();
                dialog.push(actor->getName() + " attacks!");
            }
            else if (Random::RandomBool(0.05))
            {
                Skill healSkill = mob->chooseHealingSkill();
                std::cout << "[TURN] Mob chooses healing skill: " << healSkill.getName() << "\n";
                currentTurn->chooseSkill(healSkill);
                dialog.push(mob->getName() + " uses healing skill: " + healSkill.getName());
            }
            else if (Random::RandomBool(mob->getskillingProbability()))
            {
                Skill damageSkill = mob->chooseDamageSkill();
                std::cout << "[TURN] Mob chooses damage skill: " << damageSkill.getName() << "\n";
                currentTurn->chooseSkill(damageSkill);
                dialog.push(mob->getName() + " uses skill: " + damageSkill.getName());
            }
            else
            {
                std::cout << "[TURN] Mob chooses basic attack.\n";
                currentTurn->chooseAttack();
                dialog.push(mob->getName() + " attacks!");
            }

            currentTurn->setTarget(player);
        }
        else
        {
            std::cout << "[TURN] Waiting for player input.\n";
            currentState = ChamberState::Waiting;
        }
        return;
    }

    if (currentTurn->getState() == TurnState::Ready)
    {
        std::cout << "[TURN] Turn is ready. Executing...\n";
        currentTurn->execute();
    }

    if (currentTurn->getState() == TurnState::Executed)
    {
        Unit *actor = currentTurn->getActor();
        bool wasPlayer = (actor == player);

        std::cout << "[TURN] Turn executed. Actor: " << actor->getName() << "\n";

        dialog.push(player->getName() + ": " + std::to_string(player->getCurrentHealth()) + " HP, " + std::to_string(player->getCurrentMana()) + " MP");

        for (auto *m : mobs)
        {
            dialog.push(m->getName() + ": " + std::to_string(m->getCurrentHealth()) + " HP, " + std::to_string(m->getCurrentMana()) + " MP");
        }

        currentTurn.reset();

        if (!actor->hasDied())
        {
            std::cout << "[TURN] Re-queueing actor: " << actor->getName() << "\n";
            order.push_back(actor);
        }
        else
        {
            std::cout << "[TURN] Actor died and won't be re-queued.\n";
        }

        int before = order.size();
        order.erase(std::remove_if(order.begin(), order.end(), [](Unit *u)
                                   { return u->hasDied(); }),
                    order.end());
        int after = order.size();
        if (before != after)
            std::cout << "[ORDER] Removed " << (before - after) << " dead units from order queue.\n";

        if (wasPlayer)
        {
            currentState = ChamberState::InBattle;
        }
    }

    if (currentState == ChamberState::Waiting)
        return;

    if (player->hasDied())
    {
        std::cout << "[GAME] Player has died. Setting state to Failed.\n";

        currentState = ChamberState::Failed;

        float penaltyMultiplier = scalingFactor * (isBoss ? 1.5f : 1.0f);
        int lostExp = static_cast<int>(amount * max * 2 * penaltyMultiplier);
        int lostGold = static_cast<int>(amount * max * 10 * penaltyMultiplier);

        Character *character = dynamic_cast<Character *>(player);
        character->lostExp(lostExp, dialog);
        character->lostGold(lostGold, dialog);
        return;
    }

    if (std::all_of(mobs.begin(), mobs.end(), [](Unit *m)
                    { return m->hasDied(); }))
    {
        std::cout << "[GAME] All mobs defeated. Chamber cleared.\n";

        currentState = ChamberState::Cleared;

        Character *character = dynamic_cast<Character *>(player);
        int baseExp = 0;
        int baseGold = 0;
        std::vector<Item *> items;

        for (Unit *mobUnit : mobs)
        {
            Mob *realMob = dynamic_cast<Mob *>(mobUnit);
            if (realMob)
            {
                int mobExp = int(realMob->generateEXP() * scalingFactor);
                int mobGold = int(realMob->generateGold() * scalingFactor);

                std::cout << "[REWARD] Mob " << realMob->getName() << " -> Exp: " << mobExp << ", Gold: " << mobGold << "\n";

                baseExp += mobExp;
                baseGold += mobGold;

                realMob->generateLoot(database);
                for (auto *it : realMob->getRewardList())
                {
                    items.push_back(it);
                }
            }
        }

        if (doubleDungeon)
        {
            std::cout << "[BONUS] Double Dungeon activated. Tripling rewards.\n";

            baseExp *= 3;
            baseGold *= 3;

            for (Unit *mobUnit : mobs)
            {
                Mob *realMob = dynamic_cast<Mob *>(mobUnit);
                if (realMob)
                {
                    realMob->generateLoot(database);
                    for (auto *it : realMob->getRewardList())
                    {
                        items.push_back(it);
                    }
                }
            }
        }

        character->gainExp(baseExp, dialog);
        character->gainGold(baseGold, dialog);

        if (isSpecial)
        {
            character->gainDrops(items, dialog);
        }
        else
        {
            for (Item *item : items)
            {
                loots->push_back(item);
                dialog.push("Loot added: " + item->getName());
            }
        }

        return;
    }
}

void Chamber::replacePlayer(Character *p) { player = p; }

bool Chamber::playerWon() const { return currentState == ChamberState::Cleared; }
bool Chamber::playerLost() const { return currentState == ChamberState::Failed; }

void Chamber::buildInitiativeOrder()
{
    order.clear();
    // always start with the player (assuming player can’t “die” and rejoin)
    order.push_back(player);

    // only enqueue *alive* mobs
    for (auto *mob : mobs)
        if (!mob->hasDied())
            order.push_back(mob);

    std::sort(order.begin(), order.end(), [](Unit *a, Unit *b)
              { return a->getStats().getAgility() > b->getStats().getAgility(); });
}

Chamber::~Chamber()
{
    for (auto *mob : mobs)
        delete mob;
    mobs.clear();
    order.clear();
}

Stats randomStats()
{
    return Stats(
        Random::RandomRange(5, 15),
        Random::RandomRange(5, 15),
        Random::RandomRange(5, 15),
        Random::RandomRange(5, 15));
}

void Chamber::generateMob(int minLevel, int maxLevel, int count)
{
    if (isBoss)
    {
        int level = Random::RandomRange(minLevel, maxLevel);
        Stats stats = randomStats();
        int hp = 100 * scalingFactor, mp = 100 * scalingFactor;
        int regenH = 5 * scalingFactor, regenM = 3 * scalingFactor;
        int atk = 30 * scalingFactor;
        stats.multiplyAllStats(scalingFactor);
        switch (2)
        {
        case 0:
            mobs.push_back(new Ogre("Ogre", level, hp, hp, regenH, mp, mp, regenM, stats, atk, 0.3f));
            break;
        case 1:
            mobs.push_back(new DarkKnight("DarkKnight", level, hp, hp, regenH, mp, mp, regenM, stats, atk, 0.4f));
            break;
        case 2:
            mobs.push_back(new DemonLord("DemonLord", level, hp, hp, regenH, mp, mp, regenM, stats, atk, 0.5f));
            break;
        default:
            mobs.push_back(new Lich("Lich", level, hp, hp, regenH, mp, mp, regenM, stats, atk, 0.6f));
            break;
        }
    }
    else
    {
        std::vector<std::function<Mob *(int)>> fac = {
            [](int lvl)
            { return new Goblin("Goblin", lvl, 80, 80, 3, 50, 50, 2, randomStats(), 15, 0.3f); },
            [](int lvl)
            { return new Orc("Orc", lvl, 100, 100, 4, 40, 40, 2, randomStats(), 20, 0.2f); },
            [](int lvl)
            { return new Skeleton("Skeleton", lvl, 60, 60, 2, 30, 30, 2, randomStats(), 12, 0.25f); },
            [](int lvl)
            { return new Slime("Slime", lvl, 70, 70, 3, 35, 35, 2, randomStats(), 10, 0.15f); }};
        for (int i = 0; i < count; i++)
            mobs.push_back(fac[Random::RandomRange(0, (int)fac.size() - 1)](Random::RandomRange(minLevel, maxLevel)));
    }
}

ChamberState Chamber::getState() const { return currentState; }

std::unique_ptr<Turn> &Chamber::getCurrentTurn() { return currentTurn; }

void Chamber::finalRewarding()
{
    dialog.push("Dungeon cleared!");
    Character *character = dynamic_cast<Character *>(player);
    if (!loots->empty())
    {
        character->gainDrops(*loots, dialog); // assume loots is a pointer to vector<Item*>
        loots->clear();
    }
}

void Chamber::reset()
{

    // Delete and clear all mobs
    for (auto *mob : mobs)
    {

        delete mob;
    }
    mobs.clear();

    // Reset initiative order and dialog
    dialog = Dialog();

    // Reset current turn
    currentTurn.reset();

    // Reset state flags
    hasStarted = false;
    currentState = ChamberState::Waiting;
    order.clear();
    totalTurns = 0;
}