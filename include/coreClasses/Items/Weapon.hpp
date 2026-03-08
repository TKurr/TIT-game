#pragma once

#include "Item.hpp"

class Weapon : public Item {
private:
  int damageBonus;

public:
  Weapon(std::string id, std::string name, Rarity rarity, int damage);


  int getDamageBonus();

  void setDamageBonus(int damageBonus);

  std::string getType() override;

  float getScaledStat();
};
