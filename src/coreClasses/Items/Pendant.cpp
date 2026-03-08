#include "CoreClasses/Items/Pendant.hpp"

Pendant::Pendant(std::string id, std::string name, Rarity rarity) : Item(id, name, rarity) 
{}


std::string Pendant::getType()
{
  return "pendant";

}