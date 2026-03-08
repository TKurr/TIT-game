#pragma once

#include "Units/Unit.hpp"
#include "CoreClasses/Stats/Stats.hpp"
#include "CoreClasses/Items/Armor.hpp"
#include "CoreClasses/Items/Pendant.hpp"
#include "CoreClasses/Items/Potion.hpp"
#include "CoreClasses/Items/Weapon.hpp"
#include "RandomUtil.hpp"
#include "Dungeon/Action.hpp"
#include "CoreClasses/Effects/AttributeEffect.hpp"
#include "CoreClasses/Effects/StatsEffect.hpp"
#include "CoreClasses/Effects/BattleEffect.hpp"
class Database;

//====================== Mob Class ============================
class Mob : public Unit
{
protected:
    float healingProbability = 0.05f;
    float skillingProbability;
    int expReward;
    int goldReward;
    std::vector<Item *> rewardList;

public:
    // Constructors
    Mob(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    Mob(const Mob &);
    Mob &operator=(const Mob &);

    // Destructors
    virtual ~Mob() override;

    // Getter
    int getExpReward() const;
    float getskillingProbability() const;
    std::vector<Item *> getRewardList() const;

    // in Game Function
    virtual void generateLoot(Database &database) = 0;
    virtual int generateEXP() = 0;
    virtual int generateGold() = 0;

    // Adjust attribute by level
    void adjustByLevel();

    Skill chooseHealingSkill();
    Skill chooseDamageSkill();
};

//=================Derived Class=================

// Basic Mob
class BasicMob : public Mob
{
public:
    // Constructor
    BasicMob(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    BasicMob(const BasicMob &);
    BasicMob &operator=(const BasicMob &);

    // Destructor
    virtual ~BasicMob() override;

    // in Game Function
    int generateEXP() override;
    int generateGold() override;
    // other method
    virtual std::string getType() override;

    void generateLoot(Database &database) override;
};

// Boss Mob
class BossMob : public Mob
{
    bool rageBufferApplied; // memastikan sudah ke apply, supaya tidak double

public:
    // Constructor
    BossMob(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability);
    BossMob(const BossMob &);
    BossMob &operator=(const BossMob &);

    // Destructor
    virtual ~BossMob() override;

    // Getter
    bool getRageBufferApplied();

    // Setter
    void setRageBufferApplied(bool);

    // in game function
    int generateEXP() override;
    int generateGold() override;

    // other method
    virtual std::string getType() override;

    void generateLoot(Database &database) override;

    void takeDamage(int, Dialog &dialog) override;
};
