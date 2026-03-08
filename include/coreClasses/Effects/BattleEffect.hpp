#pragma once

class Effect;
#include "Units/Unit.hpp"
// Base class BattleEffect
class BattleEffect : public Effect
{
public:
    BattleEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    ;
    BattleEffect(const BattleEffect &other);
    virtual std::string getType();
};

//===========================Character==============================

// musuh skip n turn
class StunEffect : public BattleEffect
{
public:
    StunEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    StunEffect(const StunEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// damage dibalikkin (bebas mau full damage atau sebagian)
class ReflectEffect : public BattleEffect
{
public:
    ReflectEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    ReflectEffect(const ReflectEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// DoT
class PoisonEffect : public BattleEffect
{
public:
    PoisonEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    PoisonEffect(const PoisonEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// DoT
class BurnEffect : public BattleEffect
{
public:
    BurnEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    BurnEffect(const BurnEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// Musuh skip n turn, klo diserang efeknya ilang (bangun)
class SleepEffect : public BattleEffect
{
public:
    SleepEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    SleepEffect(const SleepEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// Mengurangi hit chance musuh
class BlindEffect : public BattleEffect
{
public:
    BlindEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    BlindEffect(const BlindEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// Mendapat extra action (ini punya ORC MOB juga) -> Brutal Strike & pulverize OGRE
class DoubleActionEffect : public BattleEffect
{
public:
    DoubleActionEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    DoubleActionEffect(const DoubleActionEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// musuh bisa menarget temannya (tambahin musuh ke list targetnya (bebas chance narget temen mereka sendiri lebih tinggi ato sama rata))
class ConfusedEffect : public BattleEffect
{
public:
    ConfusedEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    ConfusedEffect(const ConfusedEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// imun ke battleEffects
class ImmunityEffect : public BattleEffect
{
public:
    ImmunityEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    ImmunityEffect(const ImmunityEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

//======================Basic Mobs==================================

// DoT
class CorrosionEffect : public BattleEffect
{
public:
    CorrosionEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    CorrosionEffect(const CorrosionEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};

// next turn, ngambil nyawa kita
class HealthStolenEffect : public BattleEffect
{
public:
    HealthStolenEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    HealthStolenEffect(const HealthStolenEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
    int steal(Unit *, Unit *, Dialog &dialog);
};

class ParryEffect : public BattleEffect
{
public:
    ParryEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
    ParryEffect(const ParryEffect &other);
    Effect *clone() const;
    std::string getTarget();
    void apply(Unit *, Dialog &dialog) override;
    void remove(Unit *, Dialog &dialog) override;
};