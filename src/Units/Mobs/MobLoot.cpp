#include "Units/Mobs/MobLoot.hpp"

MobLoot::MobLoot(std::string name, std::string itemID, float chance){
  this->name = name;
  this->itemID = itemID;
  this->chance = chance;
}

std::string MobLoot::getName(){
  return name;
}

std::string MobLoot::getItemID(){
  return itemID;
}

float MobLoot::getChance(){
  return chance;
}