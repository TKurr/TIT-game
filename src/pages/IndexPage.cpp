#include "pages/IndexPage.hpp"
#include <iostream>

IndexPage::IndexPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : Page(window, font, pageManager, bgPath),
      shopOverlay(window, font, "", {0, 0}, {(window.getSize().x), (window.getSize().y)}, 15, sf::Color(0, 0, 0, 80)),
      newGame(window, font, "New Game", {300, 250}, {200, 50}, sf::Color(30, 35, 50, 200)),
      loadGame(window, font, "Load Game", {300, 350}, {200, 50}, sf::Color(30, 35, 50, 200)),
      title(window, font, "TIT GAME", {230, 130}, {400, 50}, 60, sf::Color::Transparent, sf::Color::White, true)

{
  addComponent(&shopOverlay);
  addComponent(&newGame);
  addComponent(&loadGame);
  addComponent(&title);

  newGame.setOnClick([&pageManager]()
                     { pageManager.switchTo(1); });
  loadGame.setOnClick([&pageManager]()
                      { pageManager.switchTo(2); });

  // window.clear();
  // window.draw(bgSprite);
  // window.display();
}

void IndexPage::onEnter()
{
  pageManager.getSessionManager().switchTo(-1);
}