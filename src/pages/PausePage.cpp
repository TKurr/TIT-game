#include "pages/PausePage.hpp"
#include <iostream>

PausePage::PausePage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : Page(window, font, pageManager, bgPath),
      exitButton(window, font, "Exit to Main Menu", {280, 275}, {230, 60}, sf::Color(30, 35, 50, 200)),
      saveButton(window, font, "Save Game", {405, 425}, {200, 60}, sf::Color(30, 35, 50, 200)),
      saveName(window, font, {195, 425}, {200, 60}, sf::Color(50, 50, 50, 200)),
      backButton(window, font, "Back to Game", {280, 125}, {230, 60}, sf::Color(30, 35, 50, 200))
{
    addComponent(&exitButton);
    addComponent(&saveButton);
    addComponent(&saveName);
    addComponent(&backButton);

    exitButton.setOnClick([&pageManager]()
                          { pageManager.switchTo(0); }); // example: switch back to IndexPage/MainMenu
    saveButton.setOnClick([&pageManager, this]()
                          {
                              std::string path = saveName.getText();
                              std::cout << "Saving game as: " << path << std::endl;
                              Database *db = pageManager.getSessionManager().getCurrentSession();
                              if (!db)
                              {
                                  return;
                              }                 
                              db->saveAll(path);
                              // TODO: Actually save game
                          });
    backButton.setOnClick([&pageManager]()
                          { pageManager.switchTo(3); }); // example: back to MainPage
}
