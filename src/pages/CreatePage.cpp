#include "pages/CreatePage.hpp"
#include <iostream>

#define LEVEL 1
#define MAX_HP 100 
#define MAX_MANA 60
#define HEALTH_REGEN 5 
#define MANA_REGEN 5
#define STRENGTH 0
#define AGILITY 0
#define INTELLIGENCE 0
#define DEFENSE 0
#define DAMAGE 30
#define EXP 0
#define MAX_EXP 15
#define MASTERY 0
#define BLOCK_CHANCE 0.25
#define EXTRA_MANA 30
#define SUMMON 0
#define SUMMON_CHANCE 0.5
#define RAGE_MULTIPLIER 1.3

CreatePage::CreatePage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : Page(window, font, pageManager, bgPath),
      createButton(window, font, "Create New Game", {300, 500}, {200, 50}, sf::Color(30, 35, 50, 255)),
      backButton(window, font, "Back", {20, 20}, {200, 50}, sf::Color(30, 35, 50, 255)),
      fighter(window, font, "Fighter", {100, 110}, {150, 40}, 16, sf::Color(30, 35, 50, 200)),
      mage(window, font, "Mage", {100, 170}, {150, 40}, 16, sf::Color(30, 35, 50, 200)),
      assassin(window, font, "Assassin", {100, 230}, {150, 40}, 16, sf::Color(30, 35, 50, 200)),
      necromancer(window, font, "Necromancer", {100, 290}, {150, 40}, 16, sf::Color(30, 35, 50, 200)),
      berserker(window, font, "Berserker", {100, 350}, {150, 40}, 16, sf::Color(30, 35, 50, 200)),
      label(window, font, "Character Name:", {95, 405}, {200, 40}, 15, sf::Color::Transparent, sf::Color::White, false),
      name(window, font, {100, 440}, {200, 40}, sf::Color(30, 35, 50, 200)),
      selectedClass(nullptr)
{
  addComponent(&createButton);
  addComponent(&backButton);
  addComponent(&fighter);
  addComponent(&mage);
  addComponent(&assassin);
  addComponent(&necromancer);
  addComponent(&berserker);
  addComponent(&label);
  addComponent(&name);

  createButton.setOnClick([&pageManager, this]()
                          { Character *character = nullptr;
                            std::cout << "Character Name: " << name.getText() << std::endl;
                            
                            if (fighter.isSelected()){
                              Fighter *chara = new Fighter(name.getText(), LEVEL, MAX_HP, MAX_HP, HEALTH_REGEN, MAX_MANA, MAX_MANA, MANA_REGEN, Stats(STRENGTH, AGILITY, INTELLIGENCE, DEFENSE), DAMAGE, SkillTree::createFighterSkillTree(), EXP, MAX_EXP, EquippedItems(), MASTERY, BLOCK_CHANCE);
                              character = chara;
                            } else if (mage.isSelected()){
                              Mage *chara = new Mage(name.getText(), LEVEL, MAX_HP, MAX_HP, HEALTH_REGEN, MAX_MANA, MAX_MANA, MANA_REGEN, Stats(STRENGTH, AGILITY, INTELLIGENCE, DEFENSE), DAMAGE, SkillTree::createMageSkillTree(), EXP, MAX_EXP, EquippedItems(), MASTERY, EXTRA_MANA);
                              character = chara;
                            } else if (assassin.isSelected()){
                              Assassin *chara = new Assassin(name.getText(), LEVEL, MAX_HP, MAX_HP, HEALTH_REGEN, MAX_MANA, MAX_MANA, MANA_REGEN, Stats(STRENGTH, AGILITY, INTELLIGENCE, DEFENSE), DAMAGE, SkillTree::createAssassinSkillTree(), EXP, MAX_EXP, EquippedItems(), MASTERY);
                              character = chara;
                            } else if (necromancer.isSelected()){
                              Necromancer *chara = new Necromancer(name.getText(), LEVEL, MAX_HP, MAX_HP, HEALTH_REGEN, MAX_MANA, MAX_MANA, MANA_REGEN, Stats(STRENGTH, AGILITY, INTELLIGENCE, DEFENSE), DAMAGE, SkillTree::createNecromancerSkillTree(), EXP, MAX_EXP, EquippedItems(), MASTERY, SUMMON, SUMMON_CHANCE);
                              character = chara;
                            } else if (berserker.isSelected()){
                              Berserker *chara = new Berserker(name.getText(), LEVEL, MAX_HP, MAX_HP, HEALTH_REGEN, MAX_MANA, MAX_MANA, MANA_REGEN, Stats(STRENGTH, AGILITY, INTELLIGENCE, DEFENSE), DAMAGE, SkillTree::createBerserkerSkillTree(), EXP, MAX_EXP, EquippedItems(), MASTERY, RAGE_MULTIPLIER);
                              character = chara;
                            }

                            Database &db = pageManager.getSessionManager().createSession(character);
                            this->setSelected(nullptr);
                            name.resetText();
                            pageManager.switchTo(3);
                          });
  backButton.setOnClick([&pageManager]()
                        { pageManager.switchTo(0); });

  fighter.setOnClick([this]()
                     { setSelected(&fighter); });
  mage.setOnClick([this]()
                  { setSelected(&mage); });
  assassin.setOnClick([this]()
                      { setSelected(&assassin); });
  necromancer.setOnClick([this]()
                         { setSelected(&necromancer); });
  berserker.setOnClick([this]()
                       { setSelected(&berserker); });
}

void CreatePage::setSelected(Focusable *newSelected)
{
  selectedClass = newSelected;
  for (auto *c : components)
  {
    Toggle *toggle = dynamic_cast<Toggle *>(c);
    if (toggle != newSelected && toggle != nullptr)
    {
      toggle->setSelected(false);
    }
  }
}