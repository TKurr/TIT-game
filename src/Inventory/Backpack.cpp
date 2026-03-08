#include "Inventory/Backpack.hpp"
#include <unordered_set>

Backpack::Backpack() : gold(0) {};

void Backpack::addItem(Item *item, int quantity)
{

    if (!hasSpaceFor(item, quantity))
    {
        throw InventoryFullException();
    }

    // Iteration for adding
    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            Slot &slot = backpackGrid[i][j];
            if (!slot.isEmpty() && !slot.isFull() && slot.isSameItem(item))
            {
                int space = 64 - slot.getCount();
                // 30 + 68
                // 30 + 34 ... + 64-34
                int toAdd = std::min(space, quantity);

                slot.setItem(item);

                slot.setCount(slot.getCount() + toAdd);
                quantity -= toAdd;
                if (quantity == 0)
                    return;
            }
        }
    }

    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            Slot &slot = backpackGrid[i][j];
            if (slot.isEmpty())
            {
                int space = 64;
                // 0 + 68

                int toAdd = std::min(space, quantity);

                slot.setItem(item);
                slot.setCount(toAdd);
                quantity -= toAdd;
                if (quantity == 0)
                    return;
            }
        }
    }
    if (quantity == 0)
        return;
}

void Backpack::removeItem(std::string id, int quantity)
{
    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            Slot &slot = backpackGrid[i][j];
            Item *currentItem = slot.getItem();
            if (!slot.isEmpty() && currentItem != nullptr && currentItem->getId() == id)
            {
                int available = slot.getCount();
                int toRemove = std::min(available, quantity);
                slot.setCount(slot.getCount() - toRemove);
                quantity -= toRemove;
                if (slot.getCount() == 0)
                {
                    slot.clear();
                }
                if (quantity == 0)
                    return;
            }
        }
    }
    if (quantity > 0)
    {
        throw ItemNotFoundException();
    }
}

bool Backpack::contains(Item *item) const
{
    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            const Slot &slot = backpackGrid[i][j];
            if (!slot.isEmpty() && slot.isSameItem(item))
            {
                return true;
            }
        }
    }
    return false;
}

int Backpack::getEmptySlotCount() const
{
    int slotCount = 0;
    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            if (backpackGrid[i][j].isEmpty())
            {
                slotCount++;
            }
        }
    }
    return slotCount;
}

int Backpack::getTotalEmptySpace() const
{
    int totalEmptySpace = 0;
    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            if (backpackGrid[i][j].isEmpty())
            {
                totalEmptySpace += 64;
            }
            else if (!backpackGrid[i][j].isFull())
            {
                totalEmptySpace += 64 - backpackGrid[i][j].getCount();
            }
        }
    }

    return totalEmptySpace;
}

const Slot &Backpack::getSlot(int row, int col) const
{
    return backpackGrid[row][col];
}

Slot &Backpack::getSlot(int row, int col)
{
    return backpackGrid[row][col];
}

bool Backpack::hasSpaceFor(Item *item, int quantity) const
{
    int totalAvailableSpace = 0;
    int emptySlotCount = this->getEmptySlotCount();

    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            const Slot &slot = backpackGrid[i][j];
            if (!slot.isEmpty() && slot.isSameItem(item))
            {
                totalAvailableSpace += (64 - slot.getCount());
            }
        }
    }

    totalAvailableSpace += emptySlotCount * 64;

    if (totalAvailableSpace < quantity)
    {
        return false;
    }

    if (emptySlotCount == 1 && quantity > 64 && totalAvailableSpace > 64)
    {
        return false;
    }
    return true;
}

int Backpack::countOf(Item *item) const
{
    int count = 0;
    if (this->contains(item) == false)
    {
        return 0;
    }

    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            const Slot &slot = backpackGrid[i][j];
            if (!slot.isEmpty() && slot.isSameItem(item))
            {
                count += slot.getCount();
            }
        }
    }

    return count;
}

void Backpack::printInventory()
{

    std::cout << "    =======================================[  I N V E N T O R Y  ]===========================================\n";
    std::cout << "    ";
    std::cout << std::left << "< Gold" << ": " << this->getGold() << std::setw(70) << " " << "Total Empty Slots: " << this->getEmptySlotCount() << " >\n\n";
    std::cout << "     ";
    for (int j = 0; j < BACKPACK_COLS; j++)
    {
        char colLabel = 'A' + j;
        std::cout << "     " << colLabel << "       ";
    }
    std::cout << std::endl;
    std::cout << "    +------------+------------+------------+------------+------------+------------+------------+------------+" << std::endl;
    for (int i = 0; i < BACKPACK_ROWS; i++)
    {
        std::cout << std::setw(3) << (i + 1) << std::setfill(' ');
        for (int j = 0; j < BACKPACK_COLS; j++)
        {
            Slot &slot = backpackGrid[i][j];
            std::cout << " | ";
            if (!slot.isEmpty() && slot.getItem() != nullptr)
            {
                std::cout << " " << std::setw(3) << slot.getItem()->getId() << " "
                          << "(" << std::right << slot.getCount() << ")" << std::setw(slot.getCount() < 10 ? 2 : 1) << " ";
            }
            else
            {
                std::cout << "          ";
            }
        }
        std::cout << " | " << std::endl;
        std::cout << "    +------------+------------+------------+------------+------------+------------+------------+------------+" << std::endl;
    }
    std::cout << "\n    Total Empty Slots: " << this->getEmptySlotCount() << std::endl;
}

// Gold
int Backpack::getGold() const
{
    return gold;
}

void Backpack::addGold(int amount)
{
    gold += amount;
}
void Backpack::removeGold(int amount)
{
    if (gold < amount)
    {
        // throw NotEnoughGoldException();
    }
    gold -= amount;
}

std::vector<Potion *> Backpack::getPotions()
{
    std::vector<Potion *> result;
    std::unordered_set<std::string> seen;

    for (int i = 0; i < BACKPACK_ROWS; ++i)
    {
        for (int j = 0; j < BACKPACK_COLS; ++j)
        {
            Slot &slot = backpackGrid[i][j];
            Item *item = slot.getItem();

            if (slot.isEmpty())
            {
            }
            else if (item == nullptr)
            {
            }
            else
            {

                if (item->getType() == "potion")
                {
                    std::string id = item->getId();
                    if (seen.find(id) == seen.end())
                    {
                        Potion *p = dynamic_cast<Potion *>(item);
                        if (p != nullptr)
                        {
                            result.push_back(p);
                            seen.insert(id);
                        }
                        else
                        {
                        }
                    }
                }
            }
        }
    }

    return result;
}
