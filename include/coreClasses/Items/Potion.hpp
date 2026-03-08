#pragma once

#include "Item.hpp"
#include "utils/Dialog.hpp"

class Unit;

class Potion : public Item
{
private:
  static int totalPotion;
  bool selfPotion; // potion dipake buat kita sendiri
public:
  Potion(std::string id, std::string name, Rarity rarity, bool selfPotion);
  bool getSelfPotion();

  std::string getType() override;
  void applyEffects(Unit *target, Dialog &dialog);
};