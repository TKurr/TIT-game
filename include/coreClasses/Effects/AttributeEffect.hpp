#pragma once

#include "CoreClasses/Effects/Effect.hpp"
#include <iostream>

class Unit;

class AttributeEffect : public Effect
{
public:
    AttributeEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    AttributeEffect(const AttributeEffect &other);
    virtual std::string getType();
};

class HealthBoostEffect : public AttributeEffect
{
public:
    HealthBoostEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    HealthBoostEffect(const HealthBoostEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

class ManaBoostEffect : public AttributeEffect
{
public:
    ManaBoostEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    ManaBoostEffect(const ManaBoostEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

class DamageBoost : public AttributeEffect
{
public:
    DamageBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    DamageBoost(const DamageBoost &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

class CriticalRateBoost : public AttributeEffect
{
public:
    CriticalRateBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    CriticalRateBoost(const CriticalRateBoost &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

class CriticalDamageBoost : public AttributeEffect
{
public:
    CriticalDamageBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    CriticalDamageBoost(const CriticalDamageBoost &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

class SummonChanceBoost : public AttributeEffect
{
public:
    SummonChanceBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    SummonChanceBoost(const SummonChanceBoost &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};