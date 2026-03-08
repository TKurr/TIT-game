#include "pages/ShopPage.hpp"
#include "pages/InventoryPage.hpp"
#include "Database/Database.hpp"
#include <iostream>

ShopPage::ShopPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, const std::string &bgPath)
    : Page(window, font, pageManager, bgPath),
      activeTab(ShopTab::ARMOR), selectedItem(nullptr),
      shopOverlay(window, font, "", {0, 0}, {(window.getSize().x), (window.getSize().y)}, 15, sf::Color(0, 0, 0, 180)),
      backButton(window, font, "Back", {20, 20}, {120, 40}, sf::Color(50, 50, 70, 255)),
      armorTabButton(window, font, "Armor", {20, 80}, {120, 40}, sf::Color(50, 50, 70, 255)),
      weaponTabButton(window, font, "Weapon", {150, 80}, {120, 40}, sf::Color(50, 50, 70, 255)),
      pendantTabButton(window, font, "Pendant", {280, 80}, {120, 40}, sf::Color(50, 50, 70, 255)),
      potionTabButton(window, font, "Potion", {410, 80}, {120, 40}, sf::Color(50, 50, 70, 255)),
      itemDesc(window, font, "Select an item to view description", {540, 40}, {260, 600}, 15, sf::Color(30, 35, 50, 255), sf::Color::White, false),
      goldText(window, font, "Gold: 1000", {540, 0}, {260, 40}, 20, sf::Color(212, 175, 55), sf::Color(255, 255, 255), false),
      buyButton(window, font, "Buy", {550, 540}, {110, 40}, sf::Color(50, 50, 70, 255)),
      sellButton(window, font, "Sell", {680, 540}, {110, 40}, sf::Color(50, 50, 70, 255))
{

    addComponent(&shopOverlay);
    addComponent(&backButton);
    addComponent(&armorTabButton);
    addComponent(&weaponTabButton);
    addComponent(&pendantTabButton);
    addComponent(&potionTabButton);
    addComponent(&itemDesc);
    addComponent(&goldText);
    addComponent(&buyButton);
    addComponent(&sellButton);

    backButton.setOnClick([&pageManager]()
                          { pageManager.switchTo(3); });

    // setFocus(&backButton);

    armorTabButton.setOnClick([this]()
                              { switchTab(ShopTab::ARMOR); });
    weaponTabButton.setOnClick([this]()
                               { switchTab(ShopTab::WEAPON); });
    pendantTabButton.setOnClick([this]()
                                { switchTab(ShopTab::PENDANT); });
    potionTabButton.setOnClick([this]()
                               { switchTab(ShopTab::POTION); });

    buyButton.setOnClick([this]()
                         { handleBuy(); });
    sellButton.setOnClick([this]()
                          { handleSell(); });

    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    db->getShop().restock();
    refreshItems();

    updateGoldText();
}

void ShopPage::setSelected(Focusable *newSelected)
{
    setFocus(newSelected);
    selectedItem = newSelected;
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    Backpack &backpack = db->getBackpack();
    Shop &shop = db->getShop();
    // db->getShop().restock();
    if (Button *button = dynamic_cast<Button *>(newSelected))
    {
        if (buttonToItem.count(button))
        {
            Shop::ShopItem *data = buttonToItem[button];
            std::string info = "Name: " + data->item->getName();
            info += "\nRarity: " + rarityToString(data->item->getRarity());
            info += "\nStock: " + std::to_string(data->stock);
            info += "\nOwned: " + std::to_string(backpack.countOf(data->item));
            info += "\nPrice: " + std::to_string(shop.calculatePrice(data->item->getRarity(), data->basePrice));
            itemDesc.setText(info);
        }
    }
}

void ShopPage::onEnter()
{
    auto *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        itemDesc.setText("No save loaded. Go pick one first!");
        refreshItems();
        updateGoldText();
        selectedItem = nullptr;
        return;
    }
    db->getShop().restock();
    refreshItems();
    selectedItem = nullptr;
    itemDesc.setText("Select an item to view description");
    updateGoldText();
}

void ShopPage::refreshItems()
{
    for (auto &button : weaponButtons)
        removeComponent(button.get());
    for (auto &button : armorButtons)
        removeComponent(button.get());
    for (auto &button : pendantButtons)
        removeComponent(button.get());
    for (auto &button : potionButtons)
        removeComponent(button.get());

    weaponButtons.clear();
    armorButtons.clear();
    pendantButtons.clear();
    potionButtons.clear();
    buttonToItem.clear();

    int columns = 3;
    int rows = 2;
    int cellWidth = 160;
    int cellHeight = 200;
    int gapX = 12, gapY = 30;
    int startX = 20;
    int startY = 140;

    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }

    auto &pool = db->getShop().getCurrentShopItems();
    std::vector<Shop::ShopItem *> filtered;

    for (auto &item : pool)
    {
        if ((activeTab == ShopTab::WEAPON && dynamic_cast<Weapon *>(item.item)) ||
            (activeTab == ShopTab::ARMOR && dynamic_cast<Armor *>(item.item)) ||
            (activeTab == ShopTab::PENDANT && dynamic_cast<Pendant *>(item.item)) ||
            (activeTab == ShopTab::POTION && dynamic_cast<Potion *>(item.item)))
        {
            filtered.push_back(&item);
        }
    }

    auto &container =
        (activeTab == ShopTab::ARMOR) ? armorButtons : (activeTab == ShopTab::WEAPON) ? weaponButtons
                                                   : (activeTab == ShopTab::PENDANT)  ? pendantButtons
                                                                                      : potionButtons;

    for (int i = 0; i < (int)filtered.size(); ++i)
    {
        int row = i / columns, col = i % columns;
        int posX = startX + col * (cellWidth + gapX);
        int posY = startY + row * (cellHeight + gapY);

        Shop::ShopItem *shopItem = filtered[i];
        std::string name = shopItem->item->getName();
        std::replace(name.begin(), name.end(), '_', ' ');
        name += "\n(" + shopItem->item->getId() + ")";

        auto button = std::make_unique<Toggle>(window, font, name, sf::Vector2f(posX, posY), sf::Vector2f(160, 200), 14, sf::Color(30, 30, 30, 255));

        button->setOnClick([this, buttonPtr = button.get()]()
                           {
            for (auto &btns : { &armorButtons, &weaponButtons, &pendantButtons, &potionButtons }) {
                for (auto &b : *btns) {
                    if (b.get() != buttonPtr) static_cast<Toggle*>(b.get())->setSelected(false);
                }
            }
            static_cast<Toggle*>(buttonPtr)->setSelected(true);
            selectedItem = buttonPtr;
            setSelected(buttonPtr); });

        buttonToItem[button.get()] = shopItem;
        addComponent(button.get());
        container.push_back(std::move(button));
    }
}

std::string ShopPage::rarityToString(Rarity rarity)
{
    switch (rarity)
    {
    case Rarity::COMMON:
        return "Common";
    case Rarity::UNCOMMON:
        return "Uncommon";
    case Rarity::RARE:
        return "Rare";
    case Rarity::EPIC:
        return "Epic";
    case Rarity::LEGENDARY:
        return "Legendary";
    case Rarity::MYTHIC:
        return "Mythic";
    default:
        return "Unknown";
    }
}

void ShopPage::handleBuy()
{
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    Backpack &backpack = db->getBackpack();
    Shop &shop = db->getShop();
    if (Button *button = dynamic_cast<Button *>(selectedItem))
    {
        if (buttonToItem.count(button))
        {
            Shop::ShopItem *data = buttonToItem[button];
            int price = shop.calculatePrice(data->item->getRarity(), data->basePrice);
            if (data->stock > 0 && backpack.getGold() >= price)
            {
                shop.buyItem(data->item->getId(), 1, backpack);
                refreshItems();
                updateGoldText();

                for (const auto &item : buttonToItem)
                {
                    if (item.second->item == data->item)
                    {
                        static_cast<Toggle *>(item.first)->setSelected(true);
                        selectedItem = item.first;
                        setSelected(item.first);
                        break;
                    }
                }
                std::cout << "Bought: " << data->item->getName() << std::endl;
            }
            else
            {
                std::cout << "Cannot buy: Not enough stock or gold!" << std::endl;
            }
        }
    }
}

void ShopPage::handleSell()
{
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    Backpack &backpack = db->getBackpack();
    Shop &shop = db->getShop();
    if (Button *button = dynamic_cast<Button *>(selectedItem))
    {
        if (buttonToItem.count(button))
        {
            Shop::ShopItem *data = buttonToItem[button];
            if (backpack.contains(data->item))
            {
                shop.sellItem(data->item, 1, backpack);
                refreshItems();
                updateGoldText();

                for (const auto &item : buttonToItem)
                {
                    if (item.second->item == data->item)
                    {
                        static_cast<Toggle *>(item.first)->setSelected(true);
                        selectedItem = item.first;
                        setSelected(item.first);
                        break;
                    }
                }
                std::cout << "Sold: " << data->item->getName() << std::endl;
            }
            else
            {
                std::cout << "Cannot sell: You don't own this item!" << std::endl;
            }
        }
    }
}

void ShopPage::switchTab(ShopTab newTab)
{
    if (activeTab != newTab)
    {
        activeTab = newTab;
        selectedItem = nullptr;
        itemDesc.setText("Select an item to view description");
        refreshItems();
    }
}

void ShopPage::updateGoldText()
{
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    Backpack &backpack = db->getBackpack();
    goldText.setText("Gold: " + std::to_string(backpack.getGold()));
}
