#pragma once

#include "Character.hpp"
#include <iostream>
#include <string>

class Necromancer : public Character
{
private:
    float summonChance;
    int summon;
    float AdditionalSummonChance;

public:
    // Constructor
    Necromancer(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int attackDamage, SkillTree *skillTree, int exp, int maxExp, EquippedItems items, int mastery, int extraMana, float summonChance);

    // Destructor
    ~Necromancer();

    // Action
    // attack -> summon anak buah, next turn anak buah memberikan damage berdasarkan intelligence
    // useSkill -> lifesteal nyawa musuh berdasarkan intelligence
    // levelUp -> menambahkan semua stat, namun intelligence paling besar
    // reset -> reset summon, setelah pertarungan selesai

    // Action
    void Attack(Unit *, Dialog &dialog) override;
    void UseSkill(Unit *, Skill, Dialog &dialog) override;
    int levelUp(Dialog &dialog) override;
    void reset(Dialog &dialog) override;

    float getSummonChance();
    void addAdditionalSummonChance(float additionalSummonChance);
    void subAdditionalSummonChance(float additionalSummonChance);

    int getSummon();
};