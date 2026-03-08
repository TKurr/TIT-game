#include "CoreClasses/Items/Weapon.hpp"


Weapon::Weapon(std::string id, std::string name, Rarity rarity, int damage) : Item(id, name, rarity) 
{
  this->damageBonus = damage;
}

int Weapon::getDamageBonus()
{
  return damageBonus;
}

void Weapon::setDamageBonus(int damageBonus)
{
  this->damageBonus = damageBonus;
}

std::string Weapon::getType()

{
  return "weapon";
}

float Weapon::getScaledStat()
{
  float scaleFactor = 1.0f;

  switch (this->rarity)
  {
  case Rarity::COMMON:
    scaleFactor = 1.0f;
    break;
  case Rarity::UNCOMMON:
    scaleFactor = 1.2f;
    break;
  case Rarity::RARE:
    scaleFactor = 1.5f;
    break;
  case Rarity::EPIC:
    scaleFactor = 2.0f;
    break;
  case Rarity::LEGENDARY:
    scaleFactor = 2.5f;
    break;
  case Rarity::MYTHIC:
    scaleFactor = 3.0f;
    break;
  }

  return (this->damageBonus * scaleFactor); // bonus dari scaledStat (nanti ditambah pas perhitungan damage)
}