#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/Toggle.hpp"
#include "components/InputBox.hpp"
#include "components/TextBox.hpp"
#include "Shop/Shop.hpp"
#include "Inventory/Backpack.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "PageManager.hpp"
#include <unordered_map>

enum class ShopTab
{
    ARMOR,
    WEAPON,
    PENDANT,
    POTION
};

class ShopPage : public Page
{
public:
    ShopPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, const std::string &bgPath);

    void setSelected(Focusable *newSelected);
    void refreshItems();
    void handleBuy();
    void handleSell();
    void switchTab(ShopTab newTab);
    void handleBack();
    void updateGoldText();
    void onEnter() override;

private:
    Button backButton;
    Button armorTabButton;
    Button weaponTabButton;
    Button pendantTabButton;
    Button potionTabButton;
    TextBox itemDesc;
    TextBox goldText;
    Button buyButton;
    Button sellButton;
    TextBox shopOverlay;

    // Buttons still per-tab
    std::unordered_map<Button *, Shop::ShopItem *> buttonToItem;
    std::vector<std::unique_ptr<Toggle>> armorButtons;
    std::vector<std::unique_ptr<Toggle>> weaponButtons;
    std::vector<std::unique_ptr<Toggle>> pendantButtons;
    std::vector<std::unique_ptr<Toggle>> potionButtons;
    std::string rarityToString(Rarity rarity);
    ShopTab activeTab;
    Focusable *selectedItem;
};
