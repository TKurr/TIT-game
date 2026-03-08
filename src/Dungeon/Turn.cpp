#include "Dungeon/Turn.hpp"
#include "Dungeon/Chamber.hpp"

//==========================Constructor/Destructor===========================
Turn::Turn(Unit *actor, std::vector<Unit *> enemies, std::vector<Unit *> teammates, std::deque<Unit *> *order, Dialog &dialog) : dialog(dialog)
{
    this->actor = actor;
    this->state = TurnState::Pending;
    this->enemies.clear();
    this->teammates.clear();
    for (auto enemy : enemies)
    {
        this->enemies.push_back(enemy);
    }
    for (auto teammate : teammates)
    {
        this->teammates.push_back(teammate);
    }

    this->order = order;
}

Turn::~Turn()
{
    delete this->action;
}

//==================================Setter===================================

void Turn::setTarget(std::vector<Unit *> target)
{

    actualTargets.clear();
    for (auto tar : target)
    {
        if (tar != nullptr)
            actualTargets.push_back(tar);
    }

    if (action != nullptr)
        state = TurnState::Ready;
}

void Turn::setTarget(Unit *target)
{
    actualTargets.clear();

    if (target != nullptr)
        actualTargets.push_back(target);

    if (action != nullptr)
        state = TurnState::Ready;
}

//==================================Getter======================================

Unit *Turn::getActor() const
{
    return this->actor;
}

Action *Turn::getAction() const
{
    return this->action;
}

std::vector<Unit *> Turn::getEnemies() const
{
    return this->enemies;
}

std::vector<Unit *> Turn::getTargets() const
{
    return this->actualTargets;
}

TurnState Turn::getState() const
{
    return this->state;
}

//==================================Battle======================================

void Turn::execute()
{
    std::cout << "\n[TRACE] --------- Turn::execute() ---------\n";

    if (action == nullptr)
    {
        std::cout << "[WARN] action is null! Skipping execution.\n";
        return;
    }

    std::cout << "[INFO] Executing action of type: " << action->getActionType()
              << " by actor: " << (actor ? actor->getName() : "null") << "\n";

    bool skipped = checkMyActiveEffects();
    if (skipped)
    {
        std::cout << "[INFO] Turn skipped due to status effects.\n";
        state = TurnState::Executed;
        return;
    }

    if (actualTargets.empty())
    {
        std::cout << "[INFO] No actual targets to process.\n";
    }

    for (Unit *target : actualTargets)
    {
        std::cout << "  -> Processing target: "
                  << (target ? target->getName() : "nullptr") << "\n";

        if (target == nullptr)
        {
            std::cout << "[WARN] Skipping null target in actualTargets.\n";
            continue;
        }

        try
        {
            std::cout << "test trey\n";

            action->process(target, dialog); // be sure action is valid & target safe
        }
        catch (const std::exception &ex)
        {
            std::cerr << "[ERROR] Exception during action->process: " << ex.what() << "\n";
        }
    }

    // Regen section
    if (actor)
    {
        int regenHP = actor->getHealthRegen();
        int regenMP = actor->getManaRegen();
        std::cout << "[INFO] Regenerating HP: " << regenHP
                  << ", MP: " << regenMP << " for " << actor->getName() << "\n";

        actor->heal(regenHP, dialog);
        actor->restoreMana(regenMP, dialog);
    }
    else
    {
        std::cout << "[ERROR] Actor is null during regen.\n";
    }

    state = TurnState::Executed;
    std::cout << "[STATE] Turn marked as Executed.\n";
}

bool Turn::checkMyActiveEffects()
{
    bool skipTurn = false;
    auto activeEffects = actor->getActiveEffects();

    for (auto *e : activeEffects)
    {
        const std::string type = e->getTarget();

        if (e->isExpired())
        {
            actor->removeEffect(e, dialog);
            continue;
        }

        if (type == "Stun" || type == "Sleep")
        {
            skipTurn = true;
            dialog.push(actor->getName() + " is " + type + " and skips their turn!");
        }

        else if (type == "Poison" || type == "Bleed" || type == "Burn" || type == "Corrosion")
        {
            e->apply(actor, dialog);
        }
        else if (type == "Confuse")
        {
            dialog.push(actor->getName() + " is confused!");
            SkillAction *skillAction = dynamic_cast<SkillAction *>(action);

            std::vector<Unit *> all;
            all.insert(all.end(), enemies.begin(), enemies.end());
            all.insert(all.end(), teammates.begin(), teammates.end());

            if (skillAction && skillAction->getSkillToUse().getIsAoE())
            {
                setTarget(all);
                dialog.push(actor->getName() + " randomly targets everyone!");
            }
            else
            {
                Unit *randTarget = Random::RandomVector(all);
                setTarget(randTarget);
                dialog.push(actor->getName() + " randomly targets " +
                            randTarget->getName() + "!");
            }
        }
        // 5) Blind: lose your target
        else if (type == "Blind")
        {
            dialog.push(actor->getName() + " is blinded and misses their target!");
            setTarget(nullptr);
        }
        // 6) DoubleAction: get to act again
        else if (type == "DoubleAction")
        {
            dialog.push(actor->getName() + " gets to act again!");
            order->push_front(actor);
        }

        // 7) Decrement duration if not permanent
        if (!e->getPermanent())
        {
            e->reduceRemainingDuration(actor, dialog);
        }
    }

    return skipTurn;
}

void Turn::chooseAttack()
{
    action = new AttackAction(this->actor);
    state = TurnState::Pending;
}

void Turn::chooseSkill(Skill skill)
{
    action = new SkillAction(this->actor, skill);
    if (skill.getIsAoE())
    {
        setTarget(enemies);
        state = TurnState::Ready;
    }
    else if (skill.getIsSelf())
    {
        setTarget(actor);
        state = TurnState::Ready;
    }
    else
    {
        state = TurnState::Pending;
    }
}

void Turn::choosePotion(Potion *potion)
{
    std::cout << "[DEBUG] choosePotion() called with: " << potion->getName() << "\n";
    std::cout << "[DEBUG] Actor pointer: " << (actor ? "valid" : "null") << "\n";
    action = new PotionAction(this->actor, *potion);

    if (potion->getSelfPotion())
    {
        std::cout << "[DEBUG] Potion is self-targeting.\n";
        std::cout << "[DEBUG] Targeting actor: " << actor->getName() << "\n"; // crash may happen here
        setTarget(actor);
        state = TurnState::Ready;
        std::cout << "ready\n";
    }
    else
    {
        std::cout << "[DEBUG] Potion is NOT self-targeting. Setting to pending.\n";
        state = TurnState::Pending;
    }
}

bool Turn::isPlayerTurn() const
{
    return dynamic_cast<Character *>(actor) != nullptr;
}

void Turn::resetTurn()
{
    state = TurnState::Pending;
    actualTargets.clear();
    dialog.clear();
}