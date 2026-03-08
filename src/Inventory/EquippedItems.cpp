#include "Inventory/EquippedItems.hpp"
#include "Units/Characters/Character.hpp"
#include "Inventory/Backpack.hpp"

EquippedItems::EquippedItems() : weapon(nullptr), armorHead(nullptr), armorChest(nullptr), armorFoot(nullptr), pendant(nullptr) {};

EquippedItems::EquippedItems(Weapon *weapon, Armor *armorHead, Armor *armorChest, Armor *armorFoot, Pendant *pendant) : weapon(weapon), armorHead(armorHead), armorChest(armorChest), armorFoot(armorFoot), pendant(pendant) {};

void EquippedItems::equip(Item *item, Backpack &backpack)
{
    if (!backpack.contains(item))
        throw ItemNotFoundException();

    backpack.removeItem(item->getId(), 1);

    ItemType itemType = getItemType(item);
    switch (itemType)
    {
    case ItemType::WEAPON:
        if (weapon != nullptr)
            throw SlotItemAlreadyEquipped();
        weapon = dynamic_cast<Weapon *>(item);
        break;

    case ItemType::ARMOR_HEAD:
        if (armorHead != nullptr)
            throw SlotItemAlreadyEquipped();
        armorHead = dynamic_cast<Armor *>(item);
        break;

    case ItemType::ARMOR_CHEST:
        if (armorChest != nullptr)
            throw SlotItemAlreadyEquipped();
        armorChest = dynamic_cast<Armor *>(item);
        break;

    case ItemType::ARMOR_FOOT:
        if (armorFoot != nullptr)
            throw SlotItemAlreadyEquipped();
        armorFoot = dynamic_cast<Armor *>(item);
        break;

    case ItemType::PENDANT:
        if (pendant != nullptr)
            throw SlotItemAlreadyEquipped();
        pendant = dynamic_cast<Pendant *>(item);
        break;
    }
}

Item *EquippedItems::unequipSlot(EquipSlot slot, Backpack &backpack)
{
    Item *currItem = getEquippedItem(slot);

    if (currItem != nullptr)
    {
        if (!backpack.hasSpaceFor(currItem, 1))
        {
            throw InventoryFullException();
        }
    }

    backpack.addItem(currItem, 1);

    switch (slot)
    {
    case EquipSlot::WEAPON:
        weapon = nullptr;
        break;
    case EquipSlot::ARMOR_HEAD:
        armorHead = nullptr;
        break;
    case EquipSlot::ARMOR_CHEST:
        armorChest = nullptr;
        break;
    case EquipSlot::ARMOR_FOOT:
        armorFoot = nullptr;
        break;
    case EquipSlot::PENDANT:
        pendant = nullptr;
        break;
    default:
        throw InvalidEquipSlotException();
    }

    return currItem;
}

bool EquippedItems::isEquipped(Item *item) const
{
    return item != nullptr && (item == weapon || item == armorHead || item == armorChest || item == armorFoot || item == pendant);
}

bool EquippedItems::isEmptySlot(EquipSlot slot) const
{
    switch (slot)
    {
    case EquipSlot::WEAPON:
        // std::cout << "weapon" << std::endl;
        return weapon == nullptr;
    case EquipSlot::ARMOR_HEAD:
        // std::cout << "armor" << std::endl;
        return armorHead == nullptr;
    case EquipSlot::ARMOR_CHEST:
        return armorChest == nullptr;
    case EquipSlot::ARMOR_FOOT:
        return armorFoot == nullptr;
    case EquipSlot::PENDANT:
        return pendant == nullptr;
    default:
        throw InvalidEquipSlotException();
    }
}

Item *EquippedItems::getEquippedItem(EquipSlot slot) const
{
    switch (slot)
    {
    case EquipSlot::WEAPON:
        return weapon;
    case EquipSlot::ARMOR_HEAD:
        return armorHead;
    case EquipSlot::ARMOR_CHEST:
        return armorChest;
    case EquipSlot::ARMOR_FOOT:
        return armorFoot;
    case EquipSlot::PENDANT:
        return pendant;
    default:
        return nullptr;
    }
}

void EquippedItems::clearAllEquipped()
{
    weapon = nullptr;
    armorHead = nullptr;
    armorChest = nullptr;
    armorFoot = nullptr;
    pendant = nullptr;
}

ItemType EquippedItems::getItemType(Item *item)
{
    if (dynamic_cast<Weapon *>(item))
    {
        return ItemType::WEAPON;
    }
    else if (dynamic_cast<Pendant *>(item))
    {
        return ItemType::PENDANT;
    }
    else if (Armor *a = dynamic_cast<Armor *>(item))
    {
        switch (a->getArmorPart())
        {
        case ArmorPart::HEAD:
            return ItemType::ARMOR_HEAD;
        case ArmorPart::CHEST:
            return ItemType::ARMOR_CHEST;
        case ArmorPart::FOOT:
            return ItemType::ARMOR_FOOT;
        default:
            break;
        }
    }
    throw InvalidItemTypeException();
}

void EquippedItems::setEquippedItems(EquipSlot equipSlot, Item *item)
{
    switch (equipSlot)
    {
    case EquipSlot::WEAPON:
        weapon = dynamic_cast<Weapon *>(item);
        break;
    case EquipSlot::ARMOR_HEAD:
        armorHead = dynamic_cast<Armor *>(item);
        break;
    case EquipSlot::ARMOR_CHEST:
        armorChest = dynamic_cast<Armor *>(item);
        break;
    case EquipSlot::ARMOR_FOOT:
        armorFoot = dynamic_cast<Armor *>(item);
        break;
    case EquipSlot::PENDANT:
        pendant = dynamic_cast<Pendant *>(item);
        break;
    default:
        throw InvalidEquipSlotException();
    }
}

void EquippedItems::printEquippedItems()
{
    std::cout << "    =====================================[  E Q U I P P E D  I T E M S  ]====================================\n\n";

    std::cout << std::left << std::setw(20) << "    Weapon" << ": " << (weapon ? weapon->getName() : "-") << std::endl;
    std::cout << std::left << std::setw(20) << "    Armor (Head)" << ": " << (armorHead ? armorHead->getName() : "-") << std::endl;
    std::cout << std::left << std::setw(20) << "    Armor (Chest)" << ": " << (armorChest ? armorChest->getName() : "-") << std::endl;
    std::cout << std::left << std::setw(20) << "    Armor (Foot)" << ": " << (armorFoot ? armorFoot->getName() : "-") << std::endl;
    std::cout << std::left << std::setw(20) << "    Pendant" << ": " << (pendant ? pendant->getName() : "-") << std::endl;
}

void EquippedItems::updateEquippedEffects(Character *character)
{
    Dialog dialog;

    std::vector<Effect *> toRemove;
    std::vector<Item *> allEquipped = {weapon, armorHead, armorChest, armorFoot, pendant};

    for (Effect *active : character->getActiveEffects())
    {
        bool stillEquipped = false;

        for (Item *item : allEquipped)
        {
            if (!item)
                continue;

            for (Effect *eff : item->getEffects())
            {
                if (active->isSame(eff))
                {
                    stillEquipped = true;
                    break;
                }
            }

            if (stillEquipped)
                break;
        }

        if (!stillEquipped)
        {
            toRemove.push_back(active);
        }
    }

    for (Effect *eff : toRemove)
    {
        character->removeEffect(eff, dialog);
    }
    for (Item *item : allEquipped)
    {
        if (!item)
        {
            continue;
        }

        auto &effects = item->getEffects();
        if (effects.empty())
        {
            continue;
        }

        for (Effect *eff : effects)
        {

            character->addActiveEffect(eff, dialog);
        }
    }
    // std::cout << "==== " << character->getName() << "'s Final Attributes and Stats ====" << std::endl;
    // std::cout << "Level: " << character->getLevel() << std::endl;
    // std::cout << "Health: " << character->getCurrentHealth() << "/" << character->getMaxHealth() << std::endl;
    // std::cout << "Mana: " << character->getCurrentMana() << "/" << character->getMaxMana() << std::endl;
    // std::cout << "Health Regen: " << character->getHealthRegen() << std::endl;
    // std::cout << "Mana Regen: " << character->getManaRegen() << std::endl;
    // std::cout << "Base Attack: " << character->getBaseAttack() << std::endl;
    // std::cout << "Additional Attack: " << character->getAdditionalAttack() << std::endl;
    // std::cout << "Crit Rate: " << character->getBaseCritRate() << "% (+" << character->getAdditionalCritRate() << "%)" << std::endl;
    // std::cout << "Crit Damage: " << character->getBaseCritDamage() << "% (+" << character->getAdditionalCritDamage() << "%)" << std::endl;

    // const Stats &s = character->getStats();
    // std::cout << "Base Strength: " << s.getBaseStrength() << " (+" << s.getAdditionalStrength() << ")" << std::endl;
    // std::cout << "Base Agility: " << s.getBaseAgility() << " (+" << s.getAdditionalAgility() << ")" << std::endl;
    // std::cout << "Base Intelligence: " << s.getBaseIntelligence() << " (+" << s.getAdditionalIntelligence() << ")" << std::endl;
    // std::cout << "Base Defense: " << s.getBaseDefense() << " (+" << s.getAdditionalDefense() << ")" << std::endl;

    // if (!character->getActiveEffects().empty())
    // {
    //     std::cout << "Active Effects:" << std::endl;
    //     for (Effect *effect : character->getActiveEffects())
    //     {
    //         std::cout << "• " << effect->getName() << " (" << effect->getDuration() << " turn(s) remaining)" << std::endl;
    //     }
    // }
}
