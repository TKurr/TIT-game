#include "coreClasses/Effects/AttributeEffect.hpp"
#include "Units/Characters/Necromancer.hpp"
#include "Units/Unit.hpp"

//----------------- AttributeEffect -----------------
AttributeEffect::AttributeEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : Effect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

std::string AttributeEffect::getType()
{
    return "Attribute";
}

AttributeEffect::AttributeEffect(const AttributeEffect &other) : Effect(
                                                                     other.name,
                                                                     other.description,
                                                                     other.duration,
                                                                     other.isPermanent,
                                                                     other.isMultiplicative,
                                                                     other.amount)
{
}

//----------------- HealthBoostEffect -----------------
HealthBoostEffect::HealthBoostEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : AttributeEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

HealthBoostEffect::HealthBoostEffect(const HealthBoostEffect &other) : AttributeEffect(
                                                                           other.name,
                                                                           other.description,
                                                                           other.duration,
                                                                           other.isPermanent,
                                                                           other.isMultiplicative,
                                                                           other.amount)
{
}

Effect *HealthBoostEffect::clone() const
{
    return new HealthBoostEffect(*this);
}

std::string HealthBoostEffect::getTarget()
{
    return "HealthBoost";
}

void HealthBoostEffect::apply(Unit *other, Dialog &dialog)
{
    int before = other->getCurrentHealth();
    int adjustedHealth = getMultiplicative()
                             ? static_cast<int>(other->getCurrentHealth() * (1.0 + this->amount))
                             : other->getCurrentHealth() + static_cast<int>(this->amount);

    adjustedHealth = std::min(adjustedHealth, other->getMaxHealth());
    other->setCurrentHealth(adjustedHealth);

    Effect::apply(other, dialog);
}

void HealthBoostEffect::remove(Unit *other, Dialog &dialog)
{
    return; // health boost remove , tidak me remove nyawa
}

//----------------- ManaBoostEffect -----------------
ManaBoostEffect::ManaBoostEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : AttributeEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

ManaBoostEffect::ManaBoostEffect(const ManaBoostEffect &other) : AttributeEffect(
                                                                     other.name,
                                                                     other.description,
                                                                     other.duration,
                                                                     other.isPermanent,
                                                                     other.isMultiplicative,
                                                                     other.amount)
{
}

Effect *ManaBoostEffect::clone() const
{
    return new ManaBoostEffect(*this);
}

std::string ManaBoostEffect::getTarget()
{
    return "ManaBoost";
}

void ManaBoostEffect::apply(Unit *other, Dialog &dialog)
{
    int before = other->getCurrentMana();
    int adjustedMana = getMultiplicative()
                           ? static_cast<int>(other->getCurrentMana() * (1.0f + this->amount))
                           : other->getCurrentMana() + static_cast<int>(this->amount);

    adjustedMana = std::min(adjustedMana, other->getMaxMana());
    other->setCurrentMana(adjustedMana);

    Effect::apply(other, dialog);
}

void ManaBoostEffect::remove(Unit *other, Dialog &dialog)
{
    return; // mana boost remove, tidak me remove mana
}

//----------------- DamageBoost -----------------
DamageBoost::DamageBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : AttributeEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

DamageBoost::DamageBoost(const DamageBoost &other) : AttributeEffect(
                                                         other.name,
                                                         other.description,
                                                         other.duration,
                                                         other.isPermanent,
                                                         other.isMultiplicative,
                                                         other.amount)
{
}

Effect *DamageBoost::clone() const
{
    return new DamageBoost(*this);
}

std::string DamageBoost::getTarget()
{
    return "DamageBoost";
}

void DamageBoost::apply(Unit *other, Dialog &dialog)
{
    std::cout << "test\n";

    int boost = getMultiplicative()
                    ? static_cast<int>(this->amount * other->getBaseAttack())
                    : static_cast<int>(this->amount);
    other->addAdditionalAttack(boost);
    std::cout << "test\n";

    Effect::apply(other, dialog);
}

void DamageBoost::remove(Unit *other, Dialog &dialog)
{
    int reduction = getMultiplicative() ? this->amount * other->getBaseAttack() : this->amount;
    other->subAdditionalAttack(reduction);

    Effect::remove(other, dialog);
}

//----------------- CriticalRateBoost -----------------
CriticalRateBoost::CriticalRateBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : AttributeEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

CriticalRateBoost::CriticalRateBoost(const CriticalRateBoost &other) : AttributeEffect(
                                                                           other.name,
                                                                           other.description,
                                                                           other.duration,
                                                                           other.isPermanent,
                                                                           other.isMultiplicative,
                                                                           other.amount)
{
}

Effect *CriticalRateBoost::clone() const
{
    return new CriticalRateBoost(*this);
}

std::string CriticalRateBoost::getTarget()
{
    return "CriticalRateBoost";
}

void CriticalRateBoost::apply(Unit *other, Dialog &dialog)
{
    other->setAdditionalCritRate(other->getAdditionalCritRate() + this->amount);
    Effect::apply(other, dialog);
}

void CriticalRateBoost::remove(Unit *other, Dialog &dialog)
{
    other->setAdditionalCritRate(other->getAdditionalCritRate() - this->amount);
    Effect::remove(other, dialog);
}

//----------------- CriticalDamageBoost -----------------

CriticalDamageBoost::CriticalDamageBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : AttributeEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

CriticalDamageBoost::CriticalDamageBoost(const CriticalDamageBoost &other) : AttributeEffect(
                                                                                 other.name,
                                                                                 other.description,
                                                                                 other.duration,
                                                                                 other.isPermanent,
                                                                                 other.isMultiplicative,
                                                                                 other.amount)
{
}

Effect *CriticalDamageBoost::clone() const
{
    return new CriticalDamageBoost(*this);
}

std::string CriticalDamageBoost::getTarget()
{
    return "CriticalDamageBoost";
}

void CriticalDamageBoost::apply(Unit *other, Dialog &dialog)
{
    other->setAdditionalCritDamage(other->getAdditionalCritDamage() + this->amount);
    Effect::apply(other, dialog);
}

void CriticalDamageBoost::remove(Unit *other, Dialog &dialog)
{
    other->setAdditionalCritDamage(other->getAdditionalCritDamage() - this->amount);
    Effect::remove(other, dialog);
}
// Summon chance boost

SummonChanceBoost::SummonChanceBoost(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : AttributeEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

SummonChanceBoost::SummonChanceBoost(const SummonChanceBoost &other) : AttributeEffect(
                                                                           other.name,
                                                                           other.description,
                                                                           other.duration,
                                                                           other.isPermanent,
                                                                           other.isMultiplicative,
                                                                           other.amount)
{
}

Effect *SummonChanceBoost::clone() const
{
    return new SummonChanceBoost(*this);
}

std::string SummonChanceBoost::getTarget()
{
    return "SummonChanceBoost";
}

void SummonChanceBoost::apply(Unit *other, Dialog &dialog)
{
    Necromancer *necromancer = dynamic_cast<Necromancer *>(other);
    if (!necromancer)
        return;

    float addedChance = isMultiplicative ? static_cast<int>(amount * necromancer->getSummonChance()) : static_cast<int>(amount);
    necromancer->addAdditionalSummonChance(addedChance);

    Effect::apply(other, dialog);
}

void SummonChanceBoost::remove(Unit *other, Dialog &dialog)
{
    Necromancer *necromancer = dynamic_cast<Necromancer *>(other);
    if (!necromancer)
        return;

    float removedChance = isMultiplicative ? static_cast<int>(amount * necromancer->getSummonChance()) : static_cast<int>(amount);
    necromancer->subAdditionalSummonChance(removedChance);

    Effect::remove(other, dialog);
}
