#pragma once

#include <iostream>
#include <string>

class Unit;

#include "CoreClasses/Effects/Effect.hpp"

class StatsEffect : public Effect
{
public:
  StatsEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  StatsEffect(const StatsEffect &other);
  virtual std::string getType();
  virtual std::string getTarget() = 0;
};

class ModifyStrengthEffect : public StatsEffect
{
public:
  ModifyStrengthEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  ModifyStrengthEffect(const ModifyStrengthEffect &other);
  Effect *clone() const;
  std::string getTarget();
  void apply(Unit *, Dialog &dialog) override;
  void remove(Unit *, Dialog &dialog) override;
};

class ModifyAgilityEffect : public StatsEffect
{
public:
  ModifyAgilityEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  ModifyAgilityEffect(const ModifyAgilityEffect &other);
  Effect *clone() const;
  std::string getTarget();
  void apply(Unit *, Dialog &dialog) override;
  void remove(Unit *, Dialog &dialog) override;
};

class ModifyIntelligenceEffect : public StatsEffect
{
public:
  ModifyIntelligenceEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  ModifyIntelligenceEffect(const ModifyIntelligenceEffect &other);
  Effect *clone() const;
  std::string getTarget();
  void apply(Unit *, Dialog &dialog) override;
  void remove(Unit *, Dialog &dialog) override;
};

class ModifyDefenseEffect : public StatsEffect
{
public:
  ModifyDefenseEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  ModifyDefenseEffect(const ModifyDefenseEffect &other);
  Effect *clone() const;
  std::string getTarget();
  void apply(Unit *, Dialog &dialog) override;
  void remove(Unit *, Dialog &dialog) override;
};

class ModifyAllStatsEffect : public StatsEffect
{
public:
  ModifyAllStatsEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  ModifyAllStatsEffect(const ModifyAllStatsEffect &other);
  Effect *clone() const;
  std::string getTarget();
  void apply(Unit *, Dialog &dialog) override;
  void remove(Unit *, Dialog &dialog) override;
};