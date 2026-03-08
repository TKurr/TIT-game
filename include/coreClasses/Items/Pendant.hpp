#pragma once

#include "Item.hpp"

class Pendant : public Item
{
private:
  int healingBonus;

public:
  Pendant(std::string id, std::string name, Rarity rarity);

  std::string getType() override;

};