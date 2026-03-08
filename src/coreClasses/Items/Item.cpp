#include "CoreClasses/items/Item.hpp"
#include "CoreClasses/Effects/Effect.hpp"

Item::Item(std::string id, std::string name, Rarity rarity) : id(id), name(name), rarity(rarity)
{
    effects = {};
}

Item::~Item()
{
    for (Effect *effect : effects)
    {
        delete effect;
    }
    effects.clear();
}

std::string Item::getId()
{
    return id;
}

std::string Item::getName()
{
    return name;
}

Rarity Item::getRarity()
{
    return rarity;
}

std::vector<Effect *> &Item::getEffects()
{
    return effects;
}

void Item::addEffect(Effect *effect)
{
    effects.push_back(effect);
}

std::string Item::getType()
{
    return "Raw Item";
}