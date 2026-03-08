#include "Inventory/Slot.hpp"


Slot::Slot() : item(nullptr), count(0) {};

Slot::Slot(Item *item, int count) : item(item), count(count) {};

void Slot::setItem(Item *item)
{
    this->item = item;
}

void Slot::setCount(int count)
{

    this->count = count;
}

Item *Slot::getItem() const
{
    return item;
}

int Slot::getCount() const
{
    return count;
}

bool Slot::isEmpty() const
{
    return item == nullptr || count == 0;
}

bool Slot::isFull() const
{
    return count == 64;
}

bool Slot::isSameItem(Item *item) const
{
    return (this->item != nullptr) && (item != nullptr) && (this->item->getId() == item->getId());
}

void Slot::clear()
{
    this->item = nullptr;
    this->count = 0;
}