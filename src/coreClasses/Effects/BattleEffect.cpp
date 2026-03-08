#include "CoreClasses/Effects/BattleEffect.hpp"
#include "CoreClasses/Effects/Effect.hpp"

#include <iostream>

//--------- BattleEffect Base ---------
BattleEffect::BattleEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : Effect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

std::string BattleEffect::getType()
{
    return "Battle";
}

BattleEffect::BattleEffect(const BattleEffect &other) : Effect(
                                                            other.name,
                                                            other.description,
                                                            other.duration,
                                                            other.isPermanent,
                                                            other.isMultiplicative,
                                                            other.amount)
{
}

//========= StunEffect =========
StunEffect::StunEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

StunEffect::StunEffect(const StunEffect &other) : BattleEffect(
                                                      other.name,
                                                      other.description,
                                                      other.duration,
                                                      other.isPermanent,
                                                      other.isMultiplicative,
                                                      other.amount)
{
}
Effect *StunEffect::clone() const { return new StunEffect(*this); }
std::string StunEffect::getTarget() { return "Stun"; }
void StunEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void StunEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= ReflectEffect =========
ReflectEffect::ReflectEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

ReflectEffect::ReflectEffect(const ReflectEffect &other) : BattleEffect(
                                                               other.name,
                                                               other.description,
                                                               other.duration,
                                                               other.isPermanent,
                                                               other.isMultiplicative,
                                                               other.amount)
{
}
Effect *ReflectEffect::clone() const { return new ReflectEffect(*this); }
std::string ReflectEffect::getTarget() { return "Reflect"; }
void ReflectEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void ReflectEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= PoisonEffect =========
PoisonEffect::PoisonEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

PoisonEffect::PoisonEffect(const PoisonEffect &other) : BattleEffect(
                                                            other.name,
                                                            other.description,
                                                            other.duration,
                                                            other.isPermanent,
                                                            other.isMultiplicative,
                                                            other.amount)
{
}
Effect *PoisonEffect::clone() const { return new PoisonEffect(*this); }
std::string PoisonEffect::getTarget() { return "Poison"; }
void PoisonEffect::apply(Unit *other, Dialog &dialog)
{
    int before = other->getCurrentHealth();
    int damage = isMultiplicative ? before * amount : amount;
    other->setCurrentHealth(before - damage);
    Effect::apply(other, dialog);
}
void PoisonEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= BurnEffect =========
BurnEffect::BurnEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

BurnEffect::BurnEffect(const BurnEffect &other) : BattleEffect(
                                                      other.name,
                                                      other.description,
                                                      other.duration,
                                                      other.isPermanent,
                                                      other.isMultiplicative,
                                                      other.amount)
{
}
Effect *BurnEffect::clone() const { return new BurnEffect(*this); }
std::string BurnEffect::getTarget() { return "Burn"; }
void BurnEffect::apply(Unit *other, Dialog &dialog)
{
    int before = other->getCurrentHealth();
    int damage = isMultiplicative ? before * amount : amount;
    other->setCurrentHealth(before - damage);
    Effect::apply(other, dialog);
}
void BurnEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= SleepEffect =========
SleepEffect::SleepEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

SleepEffect::SleepEffect(const SleepEffect &other) : BattleEffect(
                                                         other.name,
                                                         other.description,
                                                         other.duration,
                                                         other.isPermanent,
                                                         other.isMultiplicative,
                                                         other.amount)
{
}
Effect *SleepEffect::clone() const { return new SleepEffect(*this); }
std::string SleepEffect::getTarget() { return "Sleep"; }
void SleepEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void SleepEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= BlindEffect =========
BlindEffect::BlindEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

BlindEffect::BlindEffect(const BlindEffect &other) : BattleEffect(
                                                         other.name,
                                                         other.description,
                                                         other.duration,
                                                         other.isPermanent,
                                                         other.isMultiplicative,
                                                         other.amount)
{
}
Effect *BlindEffect::clone() const { return new BlindEffect(*this); }
std::string BlindEffect::getTarget() { return "Blind"; }
void BlindEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void BlindEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= DoubleActionEffect =========
DoubleActionEffect::DoubleActionEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

DoubleActionEffect::DoubleActionEffect(const DoubleActionEffect &other) : BattleEffect(
                                                                              other.name,
                                                                              other.description,
                                                                              other.duration,
                                                                              other.isPermanent,
                                                                              other.isMultiplicative,
                                                                              other.amount)
{
}
Effect *DoubleActionEffect::clone() const { return new DoubleActionEffect(*this); }
std::string DoubleActionEffect::getTarget() { return "DoubleAction"; }
void DoubleActionEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void DoubleActionEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= ConfusedEffect =========
ConfusedEffect::ConfusedEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

ConfusedEffect::ConfusedEffect(const ConfusedEffect &other) : BattleEffect(
                                                                  other.name,
                                                                  other.description,
                                                                  other.duration,
                                                                  other.isPermanent,
                                                                  other.isMultiplicative,
                                                                  other.amount)
{
}
Effect *ConfusedEffect::clone() const { return new ConfusedEffect(*this); }
std::string ConfusedEffect::getTarget() { return "Confused"; }
void ConfusedEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void ConfusedEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= ImmunityEffect =========
ImmunityEffect::ImmunityEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

ImmunityEffect::ImmunityEffect(const ImmunityEffect &other) : BattleEffect(
                                                                  other.name,
                                                                  other.description,
                                                                  other.duration,
                                                                  other.isPermanent,
                                                                  other.isMultiplicative,
                                                                  other.amount)
{
}
Effect *ImmunityEffect::clone() const { return new ImmunityEffect(*this); }
std::string ImmunityEffect::getTarget() { return "Immunity"; }
void ImmunityEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void ImmunityEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= CorrosionEffect =========
CorrosionEffect::CorrosionEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

CorrosionEffect::CorrosionEffect(const CorrosionEffect &other) : BattleEffect(
                                                                     other.name,
                                                                     other.description,
                                                                     other.duration,
                                                                     other.isPermanent,
                                                                     other.isMultiplicative,
                                                                     other.amount)
{
}
Effect *CorrosionEffect::clone() const { return new CorrosionEffect(*this); }
std::string CorrosionEffect::getTarget() { return "Corrosion"; }
void CorrosionEffect::apply(Unit *other, Dialog &dialog)
{
    int before = other->getCurrentHealth();
    int damage = isMultiplicative ? before * amount : amount;
    other->setCurrentHealth(before - damage);
    Effect::apply(other, dialog);
}
void CorrosionEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}

//========= HealthStolenEffect =========
HealthStolenEffect::HealthStolenEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

HealthStolenEffect::HealthStolenEffect(const HealthStolenEffect &other) : BattleEffect(
                                                                              other.name,
                                                                              other.description,
                                                                              other.duration,
                                                                              other.isPermanent,
                                                                              other.isMultiplicative,
                                                                              other.amount)
{
}
Effect *HealthStolenEffect::clone() const { return new HealthStolenEffect(*this); }
std::string HealthStolenEffect::getTarget() { return "HealthStolen"; }
void HealthStolenEffect::apply(Unit *other, Dialog &dialog)
{
    int before = other->getCurrentHealth();
    other->setCurrentHealth(before - amount);
    Effect::apply(other, dialog);
}
void HealthStolenEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}
int HealthStolenEffect::steal(Unit *demonlord, Unit *player, Dialog &dialog)
{
    apply(player, dialog);
    demonlord->heal(amount, dialog);
    dialog.push(demonlord->getName() + " healed for " + std::to_string((int)amount) + " from life steal.");
    return amount;
}

//========= ParryEffect =========
ParryEffect::ParryEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : BattleEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

ParryEffect::ParryEffect(const ParryEffect &other) : BattleEffect(
                                                         other.name,
                                                         other.description,
                                                         other.duration,
                                                         other.isPermanent,
                                                         other.isMultiplicative,
                                                         other.amount)
{
}
Effect *ParryEffect::clone() const { return new ParryEffect(*this); }
std::string ParryEffect::getTarget() { return "Parry"; }
void ParryEffect::apply(Unit *other, Dialog &dialog)
{
    Effect::apply(other, dialog);
}
void ParryEffect::remove(Unit *other, Dialog &dialog)
{
    Effect::remove(other, dialog);
}
