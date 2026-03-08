#include "pages/InventoryPage.hpp"
#include "pages/PageManager.hpp"
#include <sstream>

static constexpr int COLS = 8;
static constexpr int ROWS = 4;
static constexpr int MAX_STACK = 64;

InventoryPage::InventoryPage(sf::RenderWindow &w,
                             sf::Font &f,
                             PageManager &pm,
                             const std::string &bg)
    : Page(w, f, pm, bg),
      titlePage(w, f, "Inventory", {300, 20}, {380, 40}, 32, sf::Color::Transparent, sf::Color::White),
      backBtn(w, f, "Back", {20, 20}, {110, 40}, sf::Color(50, 50, 70)),
      equipBtn(w, f, "Equip", {600, 320}, {110, 40}, sf::Color(45, 49, 66)),
      unequipBtn(w, f, "Unequip", {600, 340}, {110, 40}, sf::Color(45, 49, 66)),
      infoBox(w, f, "Select an item to view details",
              {20, 453},
              {760, 130},
              18, sf::Color(32, 34, 37, 230), sf::Color(238, 238, 238), false)
{
    addComponent(&titlePage);
    addComponent(&backBtn);
    addComponent(&equipBtn);
    addComponent(&unequipBtn);
    addComponent(&infoBox);

    backBtn.setOnClick([&pm]()
                       { pm.switchTo(7); });
    equipBtn.setOnClick([this]()
                        { performEquip(); });
    unequipBtn.setOnClick([this]()
                          { if(selIndex==-1) performUnequip(selEquip); });

    buildBackpackUI();
    buildEquipUI();
    clearSelection();
}

void InventoryPage::buildBackpackUI()
{
    int startX = 40, startY = 100, cell = 70;

    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
        {
            int idx = r * COLS + c;
            auto tg = std::make_unique<Toggle>(window, font, "",
                                               sf::Vector2f(startX + c * cell, startY + r * cell),
                                               sf::Vector2f(cell - 2, cell - 2), 12, sf::Color(50, 50, 50));

            tg->setOnClick([this, idx, tgPtr = tg.get()]()
                           {
                clearSelection();
                tgPtr->setSelected(true);
                selected=tgPtr; selIndex=idx;
                showInfoFromBackpack(idx); });

            slotToggles[idx] = std::move(tg);
            addComponent(slotToggles[idx].get());
            syncBackpackSlot(idx);
        }
}

void InventoryPage::refreshAllSlots()
{
    for (int i = 0; i < ROWS * COLS; i++)
    {
        syncBackpackSlot(i);
    }
}

void InventoryPage::onEnter()
{
    refreshAllSlots();
    for (auto &[ui, _] : equipToggles)
        syncEquipSlot(ui);
    clearSelection();
}

void InventoryPage::buildEquipUI()
{
    float startX = 640;
    float startY = 40;
    float buttonWidth = 110;
    float buttonHeight = 40;
    float gapY = 20;

    struct
    {
        UIEquip k;
        std::string lbl;
    } layout[] = {
        {UIEquip::WEAPON, "Weapon"},
        {UIEquip::HHEAD, "Helm"},
        {UIEquip::HCHEST, "Chest"},
        {UIEquip::HFOOT, "Boots"},
        {UIEquip::PENDANT, "Pendant"},
    };

    for (int i = 0; i < 5; ++i)
    {
        auto &e = layout[i];
        sf::Vector2f pos(startX, startY + i * (buttonHeight + gapY));

        auto tg = std::make_unique<Toggle>(window, font, e.lbl, pos,
                                           sf::Vector2f(buttonWidth, buttonHeight), 14, sf::Color(100, 100, 140));

        tg->setOnClick([this, e, tgPtr = tg.get()]()
                       {
            clearSelection();
            tgPtr->setSelected(true);
            selected=tgPtr; selIndex=-1; selEquip=e.k;
            showInfoFromEquip(e.k); });

        equipToggles[e.k] = std::move(tg);
        addComponent(equipToggles[e.k].get());
        syncEquipSlot(e.k);
    }

    float nextY = startY + 5 * (buttonHeight + gapY);

    equipBtn.setPosition({startX, nextY});
    unequipBtn.setPosition({startX, nextY + buttonHeight + gapY});
}

void InventoryPage::syncBackpackSlot(int idx)
{
    Toggle *t = slotToggles[idx].get();
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    const Slot &s = db->getBackpack().getSlot(idx / COLS, idx % COLS);

    if (s.isEmpty())
        t->setText("");
    else
        t->setText(s.getItem()->getId());
}

void InventoryPage::syncEquipSlot(UIEquip ui)
{
    Toggle *t = equipToggles[ui].get();
    Item *it = nullptr;
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    EquippedItems &equipped = db->getEquippedItems();
    switch (ui)
    {
    case UIEquip::WEAPON:
        it = equipped.getEquippedItem(EquipSlot::WEAPON);
        break;
    case UIEquip::HHEAD:
        it = equipped.getEquippedItem(EquipSlot::ARMOR_HEAD);
        break;
    case UIEquip::HCHEST:
        it = equipped.getEquippedItem(EquipSlot::ARMOR_CHEST);
        break;
    case UIEquip::HFOOT:
        it = equipped.getEquippedItem(EquipSlot::ARMOR_FOOT);
        break;
    case UIEquip::PENDANT:
        it = equipped.getEquippedItem(EquipSlot::PENDANT);
        break;
    default:
        break;
    }

    if (it)
    {
        t->setText(it->getId());
    }
    else
    {
        switch (ui)
        {
        case UIEquip::WEAPON:
            t->setText("(Weapon)");
            break;
        case UIEquip::HHEAD:
            t->setText("(Helm)");
            break;
        case UIEquip::HCHEST:
            t->setText("(Chest)");
            break;
        case UIEquip::HFOOT:
            t->setText("(Boots)");
            break;
        case UIEquip::PENDANT:
            t->setText("(Pendant)");
            break;
        default:
            t->setText("");
            break;
        }
    }
}

void InventoryPage::showInfoFromBackpack(int idx)
{
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }

    const Slot &s = db->getBackpack().getSlot(idx / COLS, idx % COLS);
    if (s.isEmpty())
    {
        infoBox.setText("Empty");
        return;
    }

    std::string info =
        "ID   : " + s.getItem()->getId() + "\n" +
        "Name : " + s.getItem()->getName() + "\n" +
        "Qty  : " + std::to_string(s.getCount());
    infoBox.setText(info);
}

void InventoryPage::showInfoFromEquip(UIEquip ui)
{
    Item *it = nullptr;

    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    EquippedItems &equipped = db->getEquippedItems();

    switch (ui)
    {
    case UIEquip::WEAPON:
        it = equipped.getEquippedItem(EquipSlot::WEAPON);
        break;
    case UIEquip::HHEAD:
        it = equipped.getEquippedItem(EquipSlot::ARMOR_HEAD);
        break;
    case UIEquip::HCHEST:
        it = equipped.getEquippedItem(EquipSlot::ARMOR_CHEST);
        break;
    case UIEquip::HFOOT:
        it = equipped.getEquippedItem(EquipSlot::ARMOR_FOOT);
        break;
    case UIEquip::PENDANT:
        it = equipped.getEquippedItem(EquipSlot::PENDANT);
        break;
    default:
        break;
    }
    if (!it)
    {
        infoBox.setText("Empty");
        return;
    }

    std::ostringstream oss;
    oss << "ID   : " << it->getId()
        << "\nName : " << it->getName()
        << "\nEquipped";
    infoBox.setText(oss.str());
}

/* ======== selection helpers ======== */
void InventoryPage::clearSelection()
{
    if (selected)
        if (auto t = dynamic_cast<Toggle *>(selected))
            t->setSelected(false);
    selected = nullptr;
    selIndex = -1;
    selEquip = UIEquip::WEAPON;
    infoBox.setText("Select a slot");
}

/* ======== logic ======== */
bool InventoryPage::canEquipSlot(int idx) const
{
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return false;
    }

    const Slot &s = db->getBackpack().getSlot(idx / COLS, idx % COLS);
    return !s.isEmpty();
}

void InventoryPage::performEquip()
{
    if (selIndex < 0)
        return;
    if (!canEquipSlot(selIndex))
        return;
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }

    Slot &src = db->getBackpack().getSlot(selIndex / COLS, selIndex % COLS);
    Item *item = src.getItem();

    try
    {
        Character *character = db->getCharacter();

        EquippedItems &equipped = db->getEquippedItems();

        equipped.equip(item, db->getBackpack());
        equipped.updateEquippedEffects(character);

        syncBackpackSlot(selIndex);

        UIEquip ui;
        if (dynamic_cast<Weapon *>(item))
        {
            ui = UIEquip::WEAPON;
        }
        else if (auto *ar = dynamic_cast<Armor *>(item))
        {
            switch (ar->getArmorPart())
            {
            case ArmorPart::HEAD:
                ui = UIEquip::HHEAD;
                break;
            case ArmorPart::CHEST:
                ui = UIEquip::HCHEST;
                break;
            case ArmorPart::FOOT:
                ui = UIEquip::HFOOT;
                break;
            }
        }
        else if (dynamic_cast<Pendant *>(item))
        {
            ui = UIEquip::PENDANT;
        }
        else
        {
            ui = UIEquip::WEAPON;
        }

        syncEquipSlot(ui);
        showInfoFromEquip(ui);
    }
    catch (std::exception &e)
    {
        infoBox.setText(e.what());
    }
}

void InventoryPage::performUnequip(UIEquip ui)
{
    EquipSlot es =
        (ui == UIEquip::WEAPON) ? EquipSlot::WEAPON : (ui == UIEquip::HHEAD) ? EquipSlot::ARMOR_HEAD
                                                  : (ui == UIEquip::HCHEST)  ? EquipSlot::ARMOR_CHEST
                                                  : (ui == UIEquip::HFOOT)   ? EquipSlot::ARMOR_FOOT
                                                                             : EquipSlot::PENDANT;

    try
    {
        Database *db = pageManager.getSessionManager().getCurrentSession();
        if (!db)
        {
            return;
        }
        Character *character = db->getCharacter();
        Backpack &backpack = db->getBackpack();
        EquippedItems &equipped = db->getEquippedItems();

        equipped.unequipSlot(es, backpack);
        equipped.updateEquippedEffects(character);
        syncEquipSlot(ui);
        for (int i = 0; i < 32; ++i)
            syncBackpackSlot(i);
        clearSelection();
    }
    catch (std::exception &e)
    {
        infoBox.setText(e.what());
    }
}
