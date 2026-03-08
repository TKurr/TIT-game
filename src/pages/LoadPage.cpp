#include "pages/LoadPage.hpp"
#include <iostream>
#include <filesystem>

LoadPage::LoadPage(sf::RenderWindow &window, sf::Font &font, PageManager &pageManager, std::string bgPath)
    : Page(window, font, pageManager, bgPath),
      backButton(window, font, "Back", {50, 50}, {200, 50}, sf::Color(30, 35, 50, 200))
// scrollArea(window, {70.f, 110.f}, {600.f, 400.f})
{
  addComponent(&backButton);
  // addComponent(&scrollArea);

  backButton.setOnClick([&pageManager]()
                        { pageManager.switchTo(0); });

  // std::vector<std::string> saveFolders;
  const auto &sessions = pageManager.getSessionManager().getSessions();

  float startX = 70.f;
  float startY = 110.f;
  float buttonWidth = 150.f;
  float buttonHeight = 50.f;
  float gapX = 20.f;
  float gapY = 20.f;

  for (size_t i = 0; i < sessions.size(); ++i)
  {
    int col = i % 4;
    int row = i / 4;

    float x = startX + col * (buttonWidth + gapX);
    float y = startY + row * (buttonHeight + gapY);

    Button *saveButton = new Button(window, font, sessions.at(i).get()->getName(), {x, y}, {buttonWidth, buttonHeight}, sf::Color(100, 100, 200, 200));

    saveButton->setOnClick([session = sessions.at(i).get(), &pageManager, i]()
                           {
                             std::cout << "Clicked save folder: " << session->getName() << std::endl;
                             pageManager.getSessionManager().switchTo(i);
                             pageManager.switchTo(3); });

    addComponent(saveButton);
  }
}