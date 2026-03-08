#pragma once

#include <string>
#include <vector>

#include "CoreClasses/Effects/Effect.hpp"

class Skill
{
protected:
    std::string id;
    std::string name;
    int manaCost;
    int masteryCost;
    int damage;
    float effectChance;
    std::vector<Effect *> effects;
    bool isAoE;  // 1 party
    bool isSelf; // tim sendiri, klo combo ama isAoE jadi satu tim sendiri kena fireball : )

public:
    Skill()
        : id(""), name(""), manaCost(0), masteryCost(0), damage(0),
          effectChance(0.0f), isAoE(false), isSelf(false) {}

    Skill(std::string id, std::string name, int manaCost, int masteryCost, int damage, float effectChance, bool isAoE, bool isSelf)
        : id(id), name(name), manaCost(manaCost), masteryCost(masteryCost),
          damage(damage), effectChance(effectChance), isAoE(isAoE), isSelf(isSelf) {}

    bool operator==(const Skill &other) const
    {
        if (this->id != other.id ||
            this->name != other.name ||
            this->manaCost != other.manaCost ||
            this->masteryCost != other.masteryCost ||
            this->damage != other.damage ||
            this->effectChance != other.effectChance ||
            this->isAoE != other.isAoE ||
            this->isSelf != other.isSelf ||
            this->effects.size() != other.effects.size())
        {
            return false;
        }

        for (size_t i = 0; i < effects.size(); i++)
        {
            if (!((this->effects[i])->isSame((other.effects[i]))))
            {
                return false;
            }
        }

        return true;
    }

    ~Skill() {}

    // Getter
    std::string getId() const { return id; }
    std::string getName() const { return name; }
    int getManaCost() const { return manaCost; }
    int getMasteryCost() const { return masteryCost; }
    int getDamage() const { return damage; }
    float getEffectChance() const { return effectChance; }
    std::vector<Effect *> getEffects() const { return effects; }
    bool getIsAoE() const { return isAoE; }
    bool getIsSelf() const { return isSelf; }

    // Setter
    void setId(const std::string &id) { this->id = id; }
    void setName(const std::string &name) { this->name = name; }
    void setManaCost(int manaCost) { this->manaCost = manaCost; }
    void setMasteryCost(int masteryCost) { this->masteryCost = masteryCost; }
    void setDamage(int damage) { this->damage = damage; }
    void setEffectChance(float effectChance) { this->effectChance = effectChance; }
    void setEffects(const std::vector<Effect *> &effects) { this->effects = effects; }
    void setIsAoE(bool isAoE) { this->isAoE = isAoE; }
    void setIsSelf(bool isSelf) { this->isSelf = isSelf; }

    // Adder
    void addEffect(Effect *effect)
    {
        this->effects.push_back(effect);
    }

    // Apllier
    // void applyDamage(Unit* target){
    //     bool isCrit = Random::RandomBool(this->Attacker->getCritRate());
    //     int totalDamage = this->getDamage();
    //     return (isCrit) ? totalDamage * (1 + this->Attacker->getCritDamage()) : totalDamage;
    // }

    // void applyEffects(Unit* target){

    // }
};