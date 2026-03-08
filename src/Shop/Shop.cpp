#include "Shop/Shop.hpp"
#include <iostream>
#include <algorithm>

Shop::Shop()
{
    // masi set manual sementara pake addItemToPool, nanti load dari file
}

void Shop::restock()
{
    currentShopItems.clear();

    // random shuffle
    std::random_device rd;
    std::mt19937 gen(rd());

    // bagi currentShopItems per category
    std::vector<ShopItem> weapons, armors, pendants, potions;
    for (const auto &item : itemPool)
    {
        if (dynamic_cast<Weapon *>(item.item))
        {
            weapons.push_back(item);
        }
        else if (dynamic_cast<Armor *>(item.item))
        {
            armors.push_back(item);
        }
        else if (dynamic_cast<Pendant *>(item.item))
        {
            pendants.push_back(item);
        }
        else if (dynamic_cast<Potion *>(item.item))
        {
            potions.push_back(item);
        }
    }

    // shuffle buat tiap category
    shuffle(weapons.begin(), weapons.end(), gen);
    shuffle(armors.begin(), armors.end(), gen);
    shuffle(pendants.begin(), pendants.end(), gen);
    shuffle(potions.begin(), potions.end(), gen);

    // Atur pembagian disini (max 10)
    for (int i = 0; i < std::min(6, (int)armors.size()); i++)
        currentShopItems.push_back(armors[i]);
    for (int i = 0; i < std::min(6, (int)weapons.size()); i++)
        currentShopItems.push_back(weapons[i]);
    for (int i = 0; i < std::min(6, (int)potions.size()); i++)
        currentShopItems.push_back(potions[i]);
    for (int i = 0; i < std::min(6, (int)pendants.size()); i++)
        currentShopItems.push_back(pendants[i]);
}

void Shop::printCategory(const std::string &title)
{

    std::cout << "\n========================= [ " << title << " ] =========================" << std::endl;
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(25) << "Name"
              << std::setw(12) << "Rarity"
              << std::setw(8) << "Stock"
              << std::setw(10) << "Price" << std::endl;
    std::cout << std::string(63, '-') << std::endl;
}

void Shop::displayShopItems()
{

    std::cout << "\n======== S H O P ========\n\n";
    std::cout << "> Welcome to the shop!" << std::endl;
    bool hasWeapons = false, hasArmors = false, hasPendants = false, hasPotions = false;

    for (const auto &shopItem : currentShopItems)
    {
        Item *item = shopItem.item;
        std::string rarityText;

        switch (item->getRarity())
        {
        case Rarity::COMMON:
            rarityText = "Common";
            break;
        case Rarity::UNCOMMON:
            rarityText = "Uncommon";
            break;
        case Rarity::RARE:
            rarityText = "Rare";
            break;
        case Rarity::EPIC:
            rarityText = "Epic";
            break;
        case Rarity::LEGENDARY:
            rarityText = "Legendary";
            break;
        case Rarity::MYTHIC:
            rarityText = "Mythic";
            break;
        }

        std::string type;
        if (dynamic_cast<Weapon *>(item))
        {
            if (!hasWeapons)
            {
                printCategory("WEAPONS");
                hasWeapons = true;
            }
            type = "Weapon";
        }
        else if (dynamic_cast<Armor *>(item))
        {
            if (!hasArmors)
            {
                printCategory("ARMORS");
                hasArmors = true;
            }
            type = "Armor";
        }
        else if (dynamic_cast<Pendant *>(item))
        {
            if (!hasPendants)
            {
                printCategory("PENDANTS");
                hasPendants = true;
            }
            type = "Pendant";
        }
        else if (dynamic_cast<Potion *>(item))
        {
            if (!hasPotions)
            {
                printCategory("POTIONS");
                hasPotions = true;
            }
            type = "Potion";
        }

        std::cout << std::left << std::setw(8) << item->getId()
                  << std::setw(25) << item->getName()
                  << std::setw(12) << rarityText
                  << std::setw(8) << shopItem.stock
                  << std::setw(10) << calculatePrice(item->getRarity(), shopItem.basePrice)
                  << std::endl;
    }
    std::cout << std::endl;
}

void Shop::buyItem(const std::string &itemId, int quantity, Backpack &backpack)
{
    for (auto it = currentShopItems.begin(); it != currentShopItems.end(); ++it)
    {
        if (it->item->getId() == itemId)
        {
            if (it->stock < quantity)
            {
                throw NotEnoughStockException();
            }

            int price = calculatePrice(it->item->getRarity(), it->basePrice) * quantity;

            backpack.removeGold(price);

            backpack.addItem(it->item, quantity);
            it->stock -= quantity;

            // if (it->stock == 0)
            // {
            //     currentShopItems.erase(it);
            // }

            return;
        }
    }

    throw ItemNotFoundException();
}

void Shop::sellItem(Item *item, int quantity, Backpack &backpack)
{
    if (!backpack.contains(item) || item == nullptr)
    {
        throw ItemNotFoundException();
    }
    if (backpack.countOf(item) < quantity)
    {
        throw NotEnoughItemsException();
    }

    int basePrice = 0;
    Rarity rarity = item->getRarity();
    bool found = false;

    for (auto &shopItem : currentShopItems)
    {
        if (shopItem.item->getId() == item->getId())
        {
            basePrice = shopItem.basePrice;
            found = true;
            break;
        }
    }

    if (!found)
    {
        throw ItemNotFoundException();
    }

    int sellPrice = ((calculatePrice(rarity, basePrice) * 70) / 100) * quantity;

    backpack.removeItem(item->getId(), quantity);
    backpack.addGold(sellPrice);
}

int Shop::calculatePrice(Rarity rarity, int basePrice) const
{
    return basePrice * pricingFactor.at(rarity);
}

// Helpers
void Shop::addItemToPool(Item *item, int basePrice, int stock)
{
    ShopItem newItem;
    newItem.item = item;
    newItem.basePrice = basePrice;
    newItem.stock = stock;
    itemPool.push_back(newItem);
}

std::vector<Shop::ShopItem> &Shop::getItemPool()
{
    return itemPool;
}

std::vector<Shop::ShopItem> &Shop::getCurrentShopItems()
{
    return currentShopItems;
}

int Shop::getStock(Item *item) const
{
    for (const auto &shopItem : currentShopItems)
    {
        if (shopItem.item->getId() == item->getId())
        {
            return shopItem.stock;
        }
    }
    return 0;
}