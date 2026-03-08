#pragma once

#include "Page.hpp"
#include <vector>
#include <memory>
#include <stdexcept>
#include "GameSessionManager/GameSessionManager.hpp"

class PageManager
{
public:
    PageManager(sf::RenderWindow &window, sf::Font &font)
        : window(window), font(font), currentPageIndex(-1)
    {
        sessionManager.loadAllSessionsFrom("data/saves");
    }

    template <typename T, typename... Args>
    void addPage(Args &&...args)
    {
        pages.push_back(std::make_unique<T>(window, font, std::forward<Args>(args)...));
        if (currentPageIndex == -1)
            currentPageIndex = 0;
    }

    void switchTo(int index)
    {
        if (index >= 0 && index < static_cast<int>(pages.size()))
        {
            if (currentPageIndex >= 0)
            {
                pages[currentPageIndex]->onExit(); // Proper cleanup
            }
            currentPageIndex = index;
            pages[currentPageIndex]->onEnter();
        }
        else
        {
            throw std::out_of_range("Page index out of range.");
        }
    }

    void setFocus(Focusable *f)
    {
        if (currentPageIndex >= 0)
            pages[currentPageIndex]->setFocus(f);
    }

    void handleEvent(const sf::Event &e)
    {
        if (currentPageIndex >= 0)
            pages[currentPageIndex]->handleEvent(e);
    }

    void update()
    {
        if (currentPageIndex >= 0)
            pages[currentPageIndex]->update();
    }

    void draw()
    {
        if (currentPageIndex >= 0)
            pages[currentPageIndex]->draw();
    }

    Page *getCurrentPage()
    {
        if (currentPageIndex >= 0 && currentPageIndex < static_cast<int>(pages.size()))
        {
            return pages[currentPageIndex].get();
        }
        return nullptr;
    }

    GameSessionManager &getSessionManager()
    {
        return sessionManager;
    }

private:
    sf::RenderWindow &window;
    sf::Font &font;
    std::vector<std::unique_ptr<Page>> pages;
    int currentPageIndex;
    GameSessionManager sessionManager;
};