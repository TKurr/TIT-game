#ifndef SLOT_H
#define SLOT_H

#include "CoreClasses/Items/Item.hpp"
#include "Exception.hpp"
#include <vector>

class Slot
{
private:
    Item *item;
    int count;

public:
    Slot();

    Slot(Item *item, int count);

    void setItem(Item *item);
    void setCount(int count);

    Item *getItem() const;

    int getCount() const;

    bool isEmpty() const;

    bool isFull() const;

    // cek kalau item sama udah ada di slot
    bool isSameItem(Item *item) const;

    // empty slot
    void clear();
};

#endif
