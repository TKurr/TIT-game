#pragma once

#include "Page.hpp"
#include "components/Button.hpp"
#include "components/Toggle.hpp"
#include "components/TextBox.hpp"
#include "Database/Database.hpp"
#include "coreClasses/Skills/SkillTree.hpp"

#include <unordered_set>
// #include "components/SkillTreeComponent.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include "PageManager.hpp"
#include "Units/Characters/Character.hpp"
class SkillTreePage : public Page
{
public:
    SkillTreePage(sf::RenderWindow &window,
                  sf::Font &font,
                  PageManager &pageManager,
                  const std::string &bgPath);

    void onEnter() override;
    void refreshSkillTree();
    void handleUnlock();

    virtual ~SkillTreePage();

private:
    TextBox skillTreeOverlay;
    // SkillTreeComponent *skillTreeComponent;
    Button backButton;
    Button unlockButton;
    TextBox titlePage;
    TextBox masteryText;
    std::vector<Button *> skillButtons;

    Toggle *selectedSkill = nullptr;
    std::vector<std::unique_ptr<Toggle>> skillToggles;
    std::unordered_map<Toggle *, Skill> buttonToSkill;
};