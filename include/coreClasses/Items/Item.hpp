#pragma once

#include <vector>
#include <string>

class Effect;
enum class Rarity {

  COMMON,
  UNCOMMON,
  RARE,
  EPIC,
  LEGENDARY,
  MYTHIC
};

class Item
{
protected:
  std::string id;
  std::string name;
  Rarity rarity;                 // ada diatas enumnya
  std::vector<Effect *> effects; // list effect item

public:
  Item(std::string id, std::string name, Rarity rarity);

  virtual ~Item();

  std::string getId();

  std::string getName();

  Rarity getRarity();

  std::vector<Effect *> &getEffects();

  void addEffect(Effect *effect);

  virtual std::string getType();
};
