#include "CoreClasses/Effects/StatsEffect.hpp"
#include "Units/Unit.hpp"

//----------------- StatsEffect -----------------
StatsEffect::StatsEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : Effect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}

std::string StatsEffect::getType()
{
    return "Stats";
}

StatsEffect::StatsEffect(const StatsEffect &other) : Effect(
                                                         other.name,
                                                         other.description,
                                                         other.duration,
                                                         other.isPermanent,
                                                         other.isMultiplicative,
                                                         other.amount)
{
}

//----------------- ModifyStrengthEffect -----------------
ModifyStrengthEffect::ModifyStrengthEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : StatsEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}
ModifyStrengthEffect::ModifyStrengthEffect(const ModifyStrengthEffect &other) : StatsEffect(
                                                                                    other.name,
                                                                                    other.description,
                                                                                    other.duration,
                                                                                    other.isPermanent,
                                                                                    other.isMultiplicative,
                                                                                    other.amount)
{
}
Effect *ModifyStrengthEffect::clone() const
{
    return new ModifyStrengthEffect(*this);
}

std::string ModifyStrengthEffect::getTarget()
{
    return "ModifyStrength";
}

void ModifyStrengthEffect::apply(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        int base = other->getStats().getBaseStrength();
        other->getStats().addStrength(amount * base);
    }
    else
    {
        other->getStats().addStrength(amount);
    }
    Effect::apply(other, dialog);
}

void ModifyStrengthEffect::remove(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        int base = other->getStats().getBaseStrength();
        other->getStats().subtractStrength(amount * base);
    }
    else
    {
        other->getStats().subtractStrength(amount);
    }
    Effect::remove(other, dialog);
}

//----------------- ModifyAgilityEffect -----------------
ModifyAgilityEffect::ModifyAgilityEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : StatsEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}
ModifyAgilityEffect::ModifyAgilityEffect(const ModifyAgilityEffect &other) : StatsEffect(
                                                                                 other.name,
                                                                                 other.description,
                                                                                 other.duration,
                                                                                 other.isPermanent,
                                                                                 other.isMultiplicative,
                                                                                 other.amount)
{
}
Effect *ModifyAgilityEffect::clone() const
{
    return new ModifyAgilityEffect(*this);
}

std::string ModifyAgilityEffect::getTarget()
{
    return "ModifyAgility";
}

void ModifyAgilityEffect::apply(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        int base = other->getStats().getBaseAgility();
        other->getStats().addAgility(amount * base);
    }
    else
    {
        other->getStats().addAgility(amount);
    }
    Effect::apply(other, dialog);
}

void ModifyAgilityEffect::remove(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        int base = other->getStats().getBaseAgility();
        other->getStats().subtractAgility(amount * base);
    }
    else
    {
        other->getStats().subtractAgility(amount);
    }
    Effect::remove(other, dialog);
}

//----------------- ModifyIntelligenceEffect -----------------
ModifyIntelligenceEffect::ModifyIntelligenceEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : StatsEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}
ModifyIntelligenceEffect::ModifyIntelligenceEffect(const ModifyIntelligenceEffect &other) : StatsEffect(
                                                                                                other.name,
                                                                                                other.description,
                                                                                                other.duration,
                                                                                                other.isPermanent,
                                                                                                other.isMultiplicative,
                                                                                                other.amount)
{
}
Effect *ModifyIntelligenceEffect::clone() const
{
    return new ModifyIntelligenceEffect(*this);
}

std::string ModifyIntelligenceEffect::getTarget()
{
    return "ModifyIntelligence";
}

void ModifyIntelligenceEffect::apply(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        int base = other->getStats().getBaseIntelligence();
        other->getStats().addIntelligence(amount * base);
    }
    else
    {
        other->getStats().addIntelligence(amount);
    }
    Effect::apply(other, dialog);
}

void ModifyIntelligenceEffect::remove(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        int base = other->getStats().getBaseIntelligence();
        other->getStats().subtractIntelligence(amount * base);
    }
    else
    {
        other->getStats().subtractIntelligence(amount);
    }
    Effect::remove(other, dialog);
}

//----------------- ModifyDefenseEffect -----------------
ModifyDefenseEffect::ModifyDefenseEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : StatsEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}
ModifyDefenseEffect::ModifyDefenseEffect(const ModifyDefenseEffect &other) : StatsEffect(
                                                                                 other.name,
                                                                                 other.description,
                                                                                 other.duration,
                                                                                 other.isPermanent,
                                                                                 other.isMultiplicative,
                                                                                 other.amount)
{
}
Effect *ModifyDefenseEffect::clone() const
{
    return new ModifyDefenseEffect(*this);
}

std::string ModifyDefenseEffect::getTarget()
{
    return "ModifyDefense";
}

void ModifyDefenseEffect::apply(Unit *other, Dialog &dialog)
{
    int base = other->getStats().getBaseDefense();
    int additionalBefore = other->getStats().getAdditionalDefense();

    int toAdd = getMultiplicative() ? amount * base : amount;
    other->getStats().addDefense(toAdd);

    int additionalAfter = other->getStats().getAdditionalDefense();

    Effect::apply(other, dialog);
}

void ModifyDefenseEffect::remove(Unit *other, Dialog &dialog)
{
    int base = other->getStats().getBaseDefense();
    int additionalBefore = other->getStats().getAdditionalDefense();

    int toSub = getMultiplicative() ? amount * base : amount;
    other->getStats().subtractDefense(toSub);

    int additionalAfter = other->getStats().getAdditionalDefense();

    Effect::remove(other, dialog);
}

//----------------- ModifyAllStatsEffect -----------------
ModifyAllStatsEffect::ModifyAllStatsEffect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
    : StatsEffect(name, description, duration, isPermanent, isMultiplicative, amount)
{
}
ModifyAllStatsEffect::ModifyAllStatsEffect(const ModifyAllStatsEffect &other) : StatsEffect(
                                                                                    other.name,
                                                                                    other.description,
                                                                                    other.duration,
                                                                                    other.isPermanent,
                                                                                    other.isMultiplicative,
                                                                                    other.amount)
{
}
Effect *ModifyAllStatsEffect::clone() const
{
    return new ModifyAllStatsEffect(*this);
}

std::string ModifyAllStatsEffect::getTarget()
{
    return "ModifyAllStats";
}

void ModifyAllStatsEffect::apply(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        other->getStats().addAgility(amount * other->getStats().getBaseAgility());
        other->getStats().addDefense(amount * other->getStats().getBaseDefense());
        other->getStats().addIntelligence(amount * other->getStats().getBaseIntelligence());
        other->getStats().addStrength(amount * other->getStats().getBaseStrength());
    }
    else
    {
        other->getStats().addAgility(amount);
        other->getStats().addDefense(amount);
        other->getStats().addIntelligence(amount);
        other->getStats().addStrength(amount);
    }
    Effect::apply(other, dialog);
}

void ModifyAllStatsEffect::remove(Unit *other, Dialog &dialog)
{
    if (getMultiplicative())
    {
        other->getStats().subtractAgility(amount * other->getStats().getBaseAgility());
        other->getStats().subtractDefense(amount * other->getStats().getBaseDefense());
        other->getStats().subtractIntelligence(amount * other->getStats().getBaseIntelligence());
        other->getStats().subtractStrength(amount * other->getStats().getBaseStrength());
    }
    else
    {
        other->getStats().subtractAgility(amount);
        other->getStats().subtractDefense(amount);
        other->getStats().subtractIntelligence(amount);
        other->getStats().subtractStrength(amount);
    }
    Effect::remove(other, dialog);
}