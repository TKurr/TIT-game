#include "pages/DungeonPage.hpp"
#include <iostream>

DungeonPage::DungeonPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : Page(window, font, pageManager, bgPath),
      dungeonOverlay(window, font, "", {0, 0}, {(window.getSize().x), (window.getSize().y)}, 15, sf::Color(0, 0, 0, 128)),
      backButton(window, font, "Back", {20, 20}, {100, 50}, sf::Color(30, 35, 50, 200)),
      dungeonTitle(window, font, "D U N G E O N", {290, 150}, {270, 500}, 30, sf::Color::Transparent, sf::Color::White, true),
      rankEButton(window, font, "E", {50, 240}, {80, 50}, sf::Color(80, 100, 200, 220)),
      rankDButton(window, font, "D", {150, 240}, {80, 50}, sf::Color(80, 100, 200, 220)),
      rankCButton(window, font, "C", {250, 240}, {80, 50}, sf::Color(80, 100, 200, 220)),
      rankBButton(window, font, "B", {350, 240}, {80, 50}, sf::Color(80, 100, 200, 220)),
      rankAButton(window, font, "A", {450, 240}, {80, 50}, sf::Color(80, 100, 200, 220)),
      rankSButton(window, font, "S", {550, 240}, {80, 50}, sf::Color(80, 100, 200, 220)),
      specialButton(window, font, "Special", {650, 240}, {120, 50}, sf::Color(50, 50, 120, 220))
{
  addComponent(&dungeonOverlay);
  addComponent(&backButton);
  addComponent(&dungeonTitle);
  addComponent(&rankEButton);
  addComponent(&rankDButton);
  addComponent(&rankCButton);
  addComponent(&rankBButton);
  addComponent(&rankAButton);
  addComponent(&rankSButton);
  addComponent(&specialButton);

  backButton.setOnClick([&pageManager]()
                        { pageManager.switchTo(3); });

  auto selectDungeon = [&pageManager](int index)
  {
    auto *session = pageManager.getSessionManager().getCurrentSession();
    if (!session)
      return;

    Dungeon *dungeon = session->getAvailableDungeons()[index].get();
    session->setCurrentDungeon(dungeon);
    dungeon->enter(session->getCharacter());
    dungeon->update(*session);
    dungeon->update(*session);
    dungeon->update(*session);

    dungeon->update(*session);

    pageManager.switchTo(9);
  };

  // Now bind each rank button to the appropriate dungeon index
  rankEButton.setOnClick([=]()
                         { selectDungeon(0); });
  rankDButton.setOnClick([=]()
                         { selectDungeon(1); });
  rankCButton.setOnClick([=]()
                         { selectDungeon(2); });
  rankBButton.setOnClick([=]()
                         { selectDungeon(3); });
  rankAButton.setOnClick([=]()
                         { selectDungeon(4); });
  rankSButton.setOnClick([=]()
                         { selectDungeon(5); });
  specialButton.setOnClick([=]()
                           { selectDungeon(6); });
}