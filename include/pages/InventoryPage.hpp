#pragma once
#include "Page.hpp"
#include "components/Button.hpp"
#include "components/Toggle.hpp"
#include "components/TextBox.hpp"
#include "Inventory/Backpack.hpp"
#include "Inventory/EquippedItems.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <array>
#include <unordered_map>

class InventoryPage : public Page
{
public:
    InventoryPage(sf::RenderWindow &w,
                  sf::Font &f,
                  PageManager &pm,
                  const std::string &bg);

private:
    Button backBtn;
    Button equipBtn;
    Button unequipBtn;
    TextBox infoBox;

    std::array<std::unique_ptr<Toggle>, 32> slotToggles;

    enum class UIEquip
    {
        WEAPON,
        HHEAD,
        HCHEST,
        HFOOT,
        PENDANT
    };
    std::unordered_map<UIEquip, std::unique_ptr<Toggle>> equipToggles;

    Focusable *selected = nullptr;
    int selIndex = -1;
    UIEquip selEquip = UIEquip::WEAPON;
    TextBox titlePage;

    void buildBackpackUI();
    void buildEquipUI();
    void clearSelection();
    void syncBackpackSlot(int idx);
    void syncEquipSlot(UIEquip ui);
    void showInfoFromBackpack(int idx);
    void showInfoFromEquip(UIEquip ui);
    void refreshAllSlots();
    void onEnter();

    bool canEquipSlot(int idx) const;
    void performEquip();
    void performUnequip(UIEquip ui);
};
