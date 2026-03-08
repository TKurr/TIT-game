// std::string name;
// int level;

// int exp;
// int maxExp;
// berarti <Exp>/<maxExp>

// int gold;
// int mastery;

// int currentHealth;
// int maxHealth;
// health: <currentHealth>/<maxHealth>
// int healthRegen;

// int currentMana;
// int maxMana;
// mana: <currentMana>/<maxMana>
// int manaRegen;

// int baseAttack;
// int additionalAttack;
// atk: <baseAttack> + additionalAttack

// stats

// int baseStrength;
// int additionalStrength;
// str: <baseStrength> + additionalStrength

// int baseAgility;
// int additionalAgility;
// agi: <baseAgility> + additionalAgility

// int baseDefense;
// int additionalDefense;
// def: <baseDefense> + additionalDefense

// int additionalIntelligence;
// int baseIntelligence;
// int: <baseIntelligence> + additionalIntelligence

#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/TextBox.hpp"
#include "Units/Characters/Character.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

class ProfilePage : public Page
{
public:
    ProfilePage(sf::RenderWindow &window,
                sf::Font &font,
                PageManager &pageManager,
                const std::string &bgPath); // pass the character to display

    void refreshInfo(); // call if stats change in-game
    void onEnter() override;

private:
    Button backButton;

    // one TextBox per line of info
    TextBox shopOverlay;
    TextBox nameText;
    TextBox levelText;
    TextBox expText;
    TextBox masteryText;
    TextBox hpText;
    TextBox hpRegenText;
    TextBox mpText;
    TextBox mpRegenText;
    TextBox atkText;
    TextBox strText;
    TextBox agiText;
    TextBox defText;
    TextBox intText;

    Button backpack;
    Button skillTree;
    // helper to register every TextBox in one go
    void addInfoBox(TextBox &box);
};
