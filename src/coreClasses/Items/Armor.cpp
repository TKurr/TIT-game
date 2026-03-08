#include "coreClasses/Items/Armor.hpp"


Armor::Armor(std::string id, std::string name, Rarity rarity, ArmorPart armorPart, int defenseBonus) : Item( id, name, rarity)
{
    this->armorPart = armorPart;
    this->defenseBonus = defenseBonus;
}

ArmorPart Armor::getArmorPart()
{
    return this->armorPart;
}

int Armor::getDefenseBonus()
{
    return this->defenseBonus;
}

void Armor::setArmorPart(ArmorPart armorPart)
{
    this->armorPart = armorPart;
}

void Armor::setDefenseBonus(int defenseBonus)
{
    this->defenseBonus = defenseBonus;
}

std::string Armor::getType()
{
    return "armor";
}

float Armor::getScaledStat()
{
    float scaleFactor = 0;

    switch (this->rarity)
    {
    case Rarity::COMMON:
        scaleFactor = 0;
        break;
    case Rarity::UNCOMMON:
        scaleFactor = 0.2;
        break;
    case Rarity::RARE:
        scaleFactor = 0.5;
        break;
    case Rarity::EPIC:
        scaleFactor = 1.0;
        break;
    case Rarity::LEGENDARY:
        scaleFactor = 2.0;
        break;
    case Rarity::MYTHIC:
        scaleFactor = 5.0;
        break;
    }

    return (this->defenseBonus * scaleFactor); // bonus dari scaledStat (nanti ditambah pas perhitungan defense)
}
