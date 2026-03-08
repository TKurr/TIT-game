#pragma once

#include <iostream>
#include <sstream>

class Stats
{
private:
  int baseStrength;
  int baseAgility;
  int baseIntelligence;
  int baseDefense;
  int additionalStrength;
  int additionalAgility;
  int additionalIntelligence;
  int additionalDefense;

public:
  Stats()
  {
    this->baseStrength = 100;
    this->baseAgility = 100;
    this->baseIntelligence = 100;
    this->baseDefense = 100;
    this->additionalStrength = 0;
    this->additionalAgility = 0;
    this->additionalIntelligence = 0;
    this->additionalDefense = 0;
  }

  Stats(int strength, int agility, int intelligence, int defense) : baseStrength(strength), baseAgility(agility), baseIntelligence(intelligence), baseDefense(defense)
  {
    this->additionalStrength = 0;
    this->additionalAgility = 0;
    this->additionalIntelligence = 0;
    this->additionalDefense = 0;
  }

  ~Stats() {}

  // Get Total Stats
  int getStrength() const { return this->baseStrength + this->additionalStrength; }
  int getAgility() const { return this->baseAgility + this->additionalAgility; }
  int getIntelligence() const { return this->baseIntelligence + this->additionalIntelligence; }
  int getDefense() const { return this->baseDefense + this->additionalDefense; }

  int getBaseStrength() const { return this->baseStrength; }
  int getBaseAgility() const { return this->baseAgility; }
  int getBaseIntelligence() const { return this->baseIntelligence; }
  int getBaseDefense() const { return this->baseDefense; }

  int getAdditionalStrength() const { return this->additionalStrength; }
  int getAdditionalAgility() const { return this->additionalAgility; }
  int getAdditionalIntelligence() const { return this->additionalIntelligence; }
  int getAdditionalDefense() const { return this->additionalDefense; }

  // Set Base
  void setBaseStrength(int strength) { this->baseStrength = strength; }
  void setBaseAgility(int agility) { this->baseAgility = agility; }
  void setBaseIntelligence(int intelligence) { this->baseIntelligence = intelligence; }
  void setBaseDefense(int defense) { this->baseDefense = defense; }

  // ADD Additional Base
  void addStrength(int n) { this->additionalStrength += n; }
  void addAgility(int n) { this->additionalAgility += n; }
  void addIntelligence(int n) { this->additionalIntelligence += n; }
  void addDefense(int n) { this->additionalDefense += n; }

  // SUBTRACT Additional Base
  void subtractStrength(int n) { this->additionalStrength -= n; }
  void subtractAgility(int n) { this->additionalAgility -= n; }
  void subtractIntelligence(int n) { this->additionalIntelligence -= n; }
  void subtractDefense(int n) { this->additionalDefense -= n; }

  // adjust stats by level
  void adjustStatsByLevel(int lvl)
  {
    this->baseAgility += 2 * lvl;
    this->baseDefense += 2 * lvl;
    this->baseIntelligence += 2 * lvl;
    this->baseStrength += 2 * lvl;
  }

  void multiplyAllStats(float amount)
  {
    this->baseAgility *= amount;
    this->baseDefense *= amount;
    this->baseIntelligence *= amount;
    this->baseStrength *= amount;
  }

  // reset
  void statsReset()
  {
    this->additionalAgility = 0;
    this->additionalDefense = 0;
    this->additionalIntelligence = 0;
    this->additionalStrength = 0;
  }
  std::string toString() const
  {
    std::stringstream ss;
    ss << "STR: " << this->baseStrength
       << ", AGI: " << this->baseAgility
       << ", INT: " << this->baseIntelligence
       << ", DEF: " << this->baseDefense;
    return ss.str();
  }
};