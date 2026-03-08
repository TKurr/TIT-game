#include "pages/MainPage.hpp"
#include <iostream>

MainPage::MainPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : Page(window, font, pageManager, bgPath),
      pauseButton(window, font, "Pause", {350, 10}, {100, 50}, sf::Color(30, 35, 50, 200)),
      shopButton(window, font, "Shop", {230, 250}, {180, 80}, sf::Color(40, 50, 70, 220)),
      dungeonButton(window, font, "Dungeon", {420, 250}, {180, 80}, sf::Color(40, 50, 70, 220)),
      profileButton(window, font, "Profile", {675, 10}, {100, 50}, sf::Color(30, 35, 50, 200))
{
    addComponent(&pauseButton);
    addComponent(&shopButton);
    addComponent(&dungeonButton);
    addComponent(&profileButton);

    pauseButton.setOnClick([&pageManager]()
                           { pageManager.switchTo(4); });
    shopButton.setOnClick([&pageManager]()
                          { pageManager.switchTo(6); });
    dungeonButton.setOnClick([&pageManager]()
                             { pageManager.switchTo(5); });
    profileButton.setOnClick([&pageManager]()
                             { pageManager.switchTo(7); });

    // window.clear();
    // window.draw(bgSprite);
    // window.display();
}