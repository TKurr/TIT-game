#pragma once

#include "Item.hpp"

enum class ArmorPart  {

  HEAD,
  CHEST,
  FOOT
};

class Armor : public Item {
protected:
  ArmorPart armorPart;
  int defenseBonus;

public:
  Armor(std::string id, std::string name, Rarity rarity, ArmorPart armorPart, int defenseBonus);

  ArmorPart getArmorPart(); 


  int getDefenseBonus();

  void setArmorPart(ArmorPart armorPart);

  void setDefenseBonus(int defenseBonus);

  std::string getType() override;

  float getScaledStat();
};
