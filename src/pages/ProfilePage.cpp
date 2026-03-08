#include "pages/ProfilePage.hpp"
#include <sstream>
#include "pages/PageManager.hpp"
#include <array>

static std::string twoNums(int a, int b) { return std::to_string(a) + "/" + std::to_string(b); }
static std::string plusNums(int a, int b) { return std::to_string(a) + " + " + std::to_string(b); }

ProfilePage::ProfilePage(sf::RenderWindow &window,
                         sf::Font &font,
                         PageManager &pageManager,
                         const std::string &bgPath)
    : Page(window, font, pageManager, bgPath),
      shopOverlay(window, font, "", {0, 0}, {(window.getSize().x), (window.getSize().y)}, 15, sf::Color(0, 0, 0, 128)),
      backButton(window, font, "Back", {20, 20}, {120, 40}, sf::Color(50, 50, 70, 255)),

      // Left column text boxes (startX = 40, startY = 100, spacing = 32)
      nameText(window, font, "", {50, 80 + 0 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      levelText(window, font, "", {50, 80 + 1 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      expText(window, font, "", {50, 80 + 2 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      masteryText(window, font, "", {50, 80 + 4 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      hpText(window, font, "", {50, 80 + 5 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      hpRegenText(window, font, "", {50, 80 + 6 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      mpText(window, font, "", {50, 80 + 7 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      mpRegenText(window, font, "", {50, 80 + 8 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      atkText(window, font, "", {50, 80 + 9 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      strText(window, font, "", {360, 80 + 0 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      agiText(window, font, "", {360, 80 + 1 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      defText(window, font, "", {360, 80 + 2 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      intText(window, font, "", {360, 80 + 3 * 40}, {270, 30}, 18, sf::Color::Transparent, sf::Color::White, false),
      backpack(window, font, "Backpack", {window.getSize().x - 260, 20}, {240, 40}, sf::Color(30, 30, 50, 255)),
      skillTree(window, font, "Skill Tree", {window.getSize().x - 260, 80}, {240, 40}, sf::Color(30, 30, 50, 255))
{
    addComponent(&shopOverlay);
    addComponent(&backButton);

    // Left column info
    addInfoBox(nameText);
    addInfoBox(levelText);
    addInfoBox(expText);
    addInfoBox(masteryText);
    addInfoBox(hpText);
    addInfoBox(hpRegenText);
    addInfoBox(mpText);
    addInfoBox(mpRegenText);
    addInfoBox(atkText);

    // Right column stats
    addInfoBox(strText);
    addInfoBox(agiText);
    addInfoBox(defText);
    addInfoBox(intText);

    addComponent(&backpack);
    addComponent(&skillTree);

    backButton.setOnClick([&pageManager]()
                          { pageManager.switchTo(3); });

    backpack.setOnClick([&pageManager]()
                        { pageManager.switchTo(8); });

    skillTree.setOnClick([&pageManager]()
                         { pageManager.switchTo(10); });
    refreshInfo();
}

// helper
void ProfilePage::addInfoBox(TextBox &box) { addComponent(&box); }

void ProfilePage::refreshInfo()
{

    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
    {
        return;
    }
    Character *ch = db->getCharacter();
    const Stats &s = ch->getStats();

    nameText.setText("Name   : " + ch->getName());
    levelText.setText("Level  : " + std::to_string(ch->getLevel()));
    expText.setText("Exp    : " + twoNums(ch->getExp(), ch->getMaxExp()));
    masteryText.setText("Mastery: " + std::to_string(ch->getMastery()));

    hpText.setText("Health : " + twoNums(ch->getCurrentHealth(), ch->getMaxHealth()));
    hpRegenText.setText("  HP Regen : " + std::to_string(ch->getHealthRegen()));
    mpText.setText("Mana   : " + twoNums(ch->getCurrentMana(), ch->getMaxMana()));
    mpRegenText.setText("  MP Regen : " + std::to_string(ch->getManaRegen()));

    atkText.setText("Atk    : " + plusNums(ch->getBaseAttack(), ch->getAdditionalAttack()));

    strText.setText("STR    : " + plusNums(s.getBaseStrength(), s.getAdditionalStrength()));
    agiText.setText("AGI    : " + plusNums(s.getBaseAgility(), s.getAdditionalAgility()));
    defText.setText("DEF    : " + plusNums(s.getBaseDefense(), s.getAdditionalDefense()));
    intText.setText("INT    : " + plusNums(s.getBaseIntelligence(), s.getAdditionalIntelligence()));
}

void ProfilePage::onEnter()
{
    refreshInfo();
}