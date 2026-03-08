#pragma once

#include "CoreClasses/Items/Armor.hpp"
#include "CoreClasses/Items/Weapon.hpp"
#include "CoreClasses/Items/Pendant.hpp"
#include "utils/Dialog.hpp"
class Character;
class Backpack;
enum class ItemType
{
    WEAPON,
    ARMOR_HEAD,
    ARMOR_CHEST,
    ARMOR_FOOT,
    PENDANT,
};

enum class EquipSlot
{
    WEAPON,
    ARMOR_HEAD,
    ARMOR_CHEST,
    ARMOR_FOOT,
    PENDANT
};

class EquippedItems
{
private:
    Weapon *weapon;
    Armor *armorHead;
    Armor *armorChest;
    Armor *armorFoot;
    Pendant *pendant;

public:
    EquippedItems();
    EquippedItems(Weapon *weapon, Armor *armorHead, Armor *armorChest, Armor *armorFoot, Pendant *pendant);
    // =================== MAIN ===========================
    // Equip an item
    void equip(Item *item, Backpack &backpack);

    // Unequip item slot tertentu
    Item *unequipSlot(EquipSlot slot, Backpack &backpack);

    // Display equipped items
    void printEquippedItems();
    // =================== HELPERS ===========================
    // Return true jika item sudah di equip
    bool isEquipped(Item *item) const;

    // Return true jika slot empty untuk equipslot tertentu
    bool isEmptySlot(EquipSlot slot) const;

    // Return item untuk equipslot tertentu
    Item *getEquippedItem(EquipSlot slot) const;

    // Clear semua equip slot, jadi null (dipakai ketika mati/ reset)
    void clearAllEquipped();

    void setEquippedItems(EquipSlot equipSlot, Item *item);

    ItemType getItemType(Item *item); // da

    void updateEquippedEffects(Character *character);
};