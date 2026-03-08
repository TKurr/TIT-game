#pragma once

#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include "Exception.hpp"
#include <iomanip>

#include <unordered_map>
#include "CoreClasses/Items/Item.hpp"
#include "CoreClasses/Items/Armor.hpp"
#include "CoreClasses/Items/Weapon.hpp"
#include "CoreClasses/Items/Pendant.hpp"
#include "CoreClasses/Items/Potion.hpp"

#include "Inventory/Backpack.hpp"
#include "Inventory/EquippedItems.hpp"

class Shop
{

public:
    struct ShopItem
    {
        Item *item;
        int basePrice;
        int stock;
    };
    // =========================== MAIN ==========================
    Shop();
    void restock();
    void displayShopItems();

    void buyItem(const std::string &itemId, int quantity, Backpack &backpack);

    // Jual item jadi 70% harga
    void sellItem(Item *item, int quantity, Backpack &backpack);

    // Hitung harga pake pricing factor
    int calculatePrice(Rarity rarity, int basePrice) const;

    // =========================== Helpers ==========================
    void addItemToPool(Item *item, int basePrice, int stock);

    void printCategory(const std::string &title);

    std::vector<ShopItem> &getItemPool();

    std::vector<ShopItem> &getCurrentShopItems();

    int getStock(Item *item) const;

private:
    std::vector<ShopItem> currentShopItems;
    std::vector<ShopItem> itemPool;
    std::unordered_map<Rarity, int> pricingFactor = {
        {Rarity::COMMON, 1},
        {Rarity::UNCOMMON, 2},
        {Rarity::RARE, 5},
        {Rarity::EPIC, 10},
        {Rarity::LEGENDARY, 20},
        {Rarity::MYTHIC, 50}};
};