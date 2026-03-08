#include "CoreClasses/Items/Potion.hpp"
#include "Units/Unit.hpp"

Potion::Potion(std::string id, std::string name, Rarity rarity, bool selfPotion) : Item(id, name, rarity)
{
  this->selfPotion = selfPotion;
}

std::string Potion::getType()
{
  return "potion";
}

bool Potion::getSelfPotion()
{
  return this->selfPotion;
}

void Potion::applyEffects(Unit *target, Dialog &dialog)
{
  for (int j = 0; j < this->effects.size(); j++)
  {
    target->addActiveEffect(this->effects.at(j), dialog);
    this->effects.at(j)->apply(target, dialog);
  }
}