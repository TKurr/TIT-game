#pragma once

#include <exception>

// Exception for Backpack
class InventoryFullException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Inventory is full. You cannot add more items.";
    }
};

class ItemNotFoundException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Item not found in inventory.";
    }
};

class SlotItemAlreadyEquipped : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Slot is already equipped.";
    }
};

class InvalidItemUseException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Invalid use for the item.";
    }
};

// Exception for EquipItem
class EquipSlotOccupiedException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Equip slot is already occupied.";
    }
};

class InvalidItemTypeException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Item type is unknown.";
    }
};

class InvalidEquipSlotException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Invalid slot exception.";
    }
};

// Exception for Skill usage
class ManaNotEnoughException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Mana is not enough to use this skill.";
    }
};

class SkillNotExist : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Skill does not exist! choose another skill plissss.";
    }
};

// Exception for Shop
class NotEnoughGoldException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Not enough gold.";
    }
};

class NotEnoughStockException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Not enough stock.";
    }
};

class NotEnoughItemsException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Not enough items.";
    }
};

class SkillNotFoundInSkillTreeException : public std::exception {
public:
    const char *what() const noexcept override {
        return "Skill not found in the skill tree.";
    }
};

class SkillAlreadyUnlockedException : public std::exception {
public:
    const char *what() const noexcept override {
        return "Skill is already unlocked.";
    }
};

class InsufficientMasteryException : public std::exception {
public:
    const char *what() const noexcept override {
        return "Insufficient mastery points to unlock the skill.";
    }
};

class ParentSkillLockedException : public std::exception {
public:
    const char *what() const noexcept override {
        return "Cannot unlock skill because its parent skill is locked.";
    }
};

class VectorEmptyException : public std::exception {
public:
    const char* what() const noexcept override {
        return "The vector is empty.";
    }
};

class SkillNotFoundInVector : public std::exception {
public:
    const char* what() const noexcept override {
        return "Skill not found in the vector.";
    }
};
// Exception for load
class FileOpenException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Error loading configuration file.";
    }
};

class InvalidLineFormatException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Invalid line format in backpack configuration.";
    }
};

class InvalidQuantityException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Invalid quantity (must be 64 or less) in backpack configuration.";
    }
};

class UnknownRarityException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "Unknown rarity of item";
    }
};