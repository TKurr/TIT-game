#pragma once

#include "CoreClasses/Stats/Stats.hpp"
#include "CoreClasses/Items/Potion.hpp"
#include "Exception.hpp"
#include "Dungeon/Action.hpp"
#include "utils/Dialog.hpp"
#include <iostream>
#include <random>
#include <vector>

class Skill;
class Effect;
class RandomUtil;

class Unit
{
protected:
    // Derived attribute
    std::string name;
    int level;
    float baseCritRate;   // in percentage
    float baseCritDamage; // in percentage
    float additionalCritRate;
    float additionalCritDamage;
    int currentHealth;
    int maxHealth;
    int healthRegen;
    int currentMana;
    int maxMana;
    int manaRegen;
    int baseAttack;
    int additionalAttack;
    Stats stats;
    std::vector<Skill> skills;
    std::vector<Effect *> activeEffects;

public:
    // Constructors
    Unit(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack);
    Unit(const Unit &);
    Unit &operator=(const Unit &);

    // Destructor
    virtual ~Unit();

    // Getter
    std::string getName() const;
    int getCurrentHealth() const;
    int getMaxHealth() const;
    int getHealthRegen() const;
    int getCurrentMana() const;
    int getMaxMana() const;
    int getManaRegen() const;
    int getLevel() const;
    Stats &getStats(); // modifyable
    int getBaseAttack() const;
    int getAttack();
    std::vector<Skill> &getSkills();
    std::vector<Effect *> &getActiveEffects();
    float getBaseCritRate() const;
    float getBaseCritDamage() const;
    float getCritRate() const;
    float getCritDamage() const;
    float getAdditionalCritRate() const;
    float getAdditionalCritDamage() const;

    // Setter
    void setName(std::string name);
    void setCurrentHealth(int currentHealth);
    void setMaxHealth(int maxHealth);
    void setHealthRegen(int healthRegen);
    void setCurrentMana(int currentMana);
    void setMaxMana(int maxmana);
    void setManaRegen(int manaRegen);
    void setStats(Stats stats);
    void setBaseAttack(int baseAttack);
    void addAdditionalAttack(int additionalDamage);
    void subAdditionalAttack(int additionalDamage);
    void setLevel(int level);
    void setBaseCritRate(float critRate);
    void setBaseCritDamage(float critDmg);
    void setAdditionalCritRate(float critRate);
    void setAdditionalCritDamage(float critDamage);

    // Essential Function
    virtual void takeDamage(int, Dialog &dialog);
    virtual void heal(int, Dialog &dialog);
    virtual void restoreMana(int, Dialog &dialog);
    virtual void addSkill(Skill);    // buat MOb
    virtual void removeSkill(Skill); // buat MOB
    virtual void addActiveEffect(Effect *, Dialog &dialog);
    virtual void removeEffect(Effect *, Dialog &dialog);

    // Action
    virtual void Attack(Unit *, Dialog &dialog);
    virtual void UseSkill(Unit *, Skill, Dialog &dialog);

    // Reset
    virtual void reset(Dialog &dialog); // turunan banyak yang di reset

    // State
    bool hasDied();

    // Finder
    bool effectExist(Effect *);
    bool skillExist(Skill);

    // Get Type
    virtual std::string getType();

    // level up
    void adjustAttributeByLevel(int lvl);

    // SKill finder
    Skill findSkill(const std::vector<Skill> &skills, const std::string &id);
};