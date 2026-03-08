#include "pages/SkillTreePage.hpp"
#include "pages/PageManager.hpp"
#include "Database/Database.hpp"
#include <iostream>

SkillTreePage::SkillTreePage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, const std::string &bgPath)
    : Page(window, font, pageManager, bgPath),
      skillTreeOverlay(window, font, "", sf::Vector2f(0, 0), sf::Vector2f(window.getSize().x, window.getSize().y), 15, sf::Color(0, 0, 0, 128)),
      backButton(window, font, "Back", sf::Vector2f(20, 20), sf::Vector2f(100, 50), sf::Color(30, 35, 50, 200)),
      unlockButton(window, font, "Unlock", sf::Vector2f(610, 75), sf::Vector2f(150, 70), sf::Color(35, 35, 35, 255)),
      titlePage(window, font, "Skill Tree", sf::Vector2f(300, 20), sf::Vector2f(380, 40), 32, sf::Color::Transparent, sf::Color::White),
      masteryText(window, font, "", {610, 30}, {270, 30}, 22, sf::Color::Transparent, sf::Color::White, false),
      selectedSkill(nullptr)
{
    addComponent(&skillTreeOverlay);
    addComponent(&backButton);
    addComponent(&titlePage);
    addComponent(&masteryText);
    addComponent(&unlockButton);

    backButton.setOnClick([&pageManager]()
                          { pageManager.switchTo(7); });

    unlockButton.setOnClick([this]()
                            { handleUnlock(); });
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
        return;
    refreshSkillTree();
}

// ===============UNLOCK==================
void SkillTreePage::handleUnlock()
{
    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db || !selectedSkill || !buttonToSkill.count(selectedSkill))
    {
        std::cout << "Unlock failed: no db or no selected\n";
        return;
    }

    Character *ch = db->getCharacter();
    Skill &skill = buttonToSkill[selectedSkill];
    if (ch->getSkillTree()->unlockSkill(skill.getId(), ch))
    {
        std::cout << "Unlocked: " << skill.getName() << "\n";
        refreshSkillTree();
    }
    else
    {
        std::cout << "Failed, skill is not available to unlock yet.\n";
    }
}

// =============== REFRESH AND VISUALIZATION ==================
void SkillTreePage::refreshSkillTree()
{
    for (auto &button : skillToggles)
        removeComponent(button.get());
    skillToggles.clear();
    buttonToSkill.clear();
    selectedSkill = nullptr;

    Database *db = pageManager.getSessionManager().getCurrentSession();
    if (!db)
        return;

    Character *ch = db->getCharacter();
    SkillTree *tree = ch->getSkillTree();

    std::unordered_set<std::string> currentSkillIds;
    for (const Skill &s : tree->getCurrentSkills())
    {
        currentSkillIds.insert(s.getId());
    }

    masteryText.setText("Mastery: " + std::to_string(ch->getMastery()));

    // group nodes by depth
    std::map<int, std::vector<Skill>> layers;
    for (const Skill &skill : tree->getAllSkills())
    {
        SkillNode *node = tree->findSkill(skill.getId());
        if (node)
        {
            layers[node->getDepth()].push_back(skill);
        }
    }
    float startY = 120.f;
    float rowSpacing = 70.f;
    float colSpacing = 270.f;
    float buttonW = 220.f;
    float buttonH = 50.f;

    for (const auto &[depth, skillsAtDepth] : layers)
    {
        float totalW = (skillsAtDepth.size() - 1) * colSpacing + 220.f;
        float startX = (window.getSize().x - totalW) / 2.f;

        for (int i = 0; i < skillsAtDepth.size(); ++i)
        {
            const Skill &skill = skillsAtDepth[i];

            sf::Color buttonColor = sf::Color(70, 70, 70);
            if (currentSkillIds.count(skill.getId()))
                buttonColor = sf::Color(100, 200, 100);

            sf::Vector2f pos(startX + i * colSpacing, startY + depth * rowSpacing);

            auto toggle = std::make_unique<Toggle>(
                window, font,
                skill.getName() + " [" + std::to_string(skill.getMasteryCost()) + "]",
                pos, sf::Vector2f(buttonW, buttonH), 18, buttonColor);

            Toggle *togglePtr = toggle.get();

            toggle->setOnClick([this, togglePtr]()
                               {
                for (auto &button : skillToggles)
                    static_cast<Toggle *>(button.get())->setSelected(false);
                togglePtr->setSelected(true);
                selectedSkill = togglePtr; });

            addComponent(togglePtr);
            buttonToSkill[togglePtr] = skill;
            skillToggles.push_back(std::move(toggle));
        }
    }
}

void SkillTreePage::onEnter()
{
    refreshSkillTree();
}

SkillTreePage::~SkillTreePage() {}