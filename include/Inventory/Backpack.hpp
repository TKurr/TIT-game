#pragma once
#include "Slot.hpp"
#include <iomanip>
#include <iostream>
#include "Exception.hpp"
#include "CoreClasses/Items/Potion.hpp"
class Backpack
{
private:
    static const int BACKPACK_ROWS = 4;
    static const int BACKPACK_COLS = 8;
    std::vector<std::vector<Slot>> backpackGrid = std::vector<std::vector<Slot>>(BACKPACK_ROWS, std::vector<Slot>(BACKPACK_COLS));

    int gold;

public:
    Backpack();

    // ================= MAIN ==========================
    // Nambah item ke backpack dengan quantitynya
    void addItem(Item *item, int quantity);

    // Remove item dengan quantitynya, dari id tertentu
    void removeItem(std::string id, int quantity);

    // Display backpack UI
    void printInventory();

    // Dapet jumlah item tertentu (TOTAL) dalam backpack
    int countOf(Item *item) const;

    // Check kalau item ada dalam backpack
    bool contains(Item *item) const;

    // ================= HELPERS ==========================
    // Cek kalo masih punya space dalam backpack untuk item tertentu (buat additem)
    bool hasSpaceFor(Item *item, int quantity) const;

    // Dapet ref slot
    const Slot &getSlot(int row, int col) const;
    Slot &getSlot(int row, int col);
    // Return empty backpack slots
    int getEmptySlotCount() const;

    // Return total empty space
    int getTotalEmptySpace() const;

    // ================= GOLD ==========================
    int getGold() const;
    void addGold(int amount);
    void removeGold(int amount); // return true kalo gold cukup

    std::vector<Potion *> getPotions();
};
