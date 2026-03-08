#include "GameSessionManager/GameSessionManager.hpp"
#include <stdexcept>
#include <fstream>
#include <filesystem>
namespace fs = std::filesystem;

Database &GameSessionManager::createSession(Character *&chara)
{
    sessions.push_back(std::make_unique<Database>(chara));
    currentIndex = static_cast<int>(sessions.size()) - 1;
    return *sessions.back();
}

Database &GameSessionManager::createSessionFromConfig(const std::string &folderPath)
{
    sessions.push_back(std::make_unique<Database>(folderPath));
    currentIndex = static_cast<int>(sessions.size()) - 1;
    return *sessions.back();
}

Database *GameSessionManager::getCurrentSession()
{
    if (!hasActiveSession())
        return nullptr;
    return sessions[currentIndex].get();
}

bool GameSessionManager::hasActiveSession() const
{
    return currentIndex >= 0 && currentIndex < static_cast<int>(sessions.size());
}

void GameSessionManager::switchTo(int index)
{
    if (index < 0 || index >= static_cast<int>(sessions.size()))
        currentIndex = -1;
    currentIndex = index;
}

int GameSessionManager::getCurrentIndex() const
{
    return currentIndex;
}

void GameSessionManager::deleteSession(int index)
{
    if (index < 0 || index >= static_cast<int>(sessions.size()))
        return;
    sessions.erase(sessions.begin() + index);
    if (currentIndex == index)
        currentIndex = -1;
    else if (currentIndex > index)
        currentIndex--;
}

int GameSessionManager::sessionCount() const
{
    return static_cast<int>(sessions.size());
}

void GameSessionManager::loadAllSessionsFrom(const std::string &baseFolderPath)
{
    sessions.clear();
    currentIndex = -1;

    for (const auto &entry : fs::directory_iterator(baseFolderPath))
    {
        if (entry.is_directory())
        {
            std::string folderName = entry.path().filename().string();

            // // Lewati folder default agar tidak error
            // if (folderName == "default")
            //     continue;

            try
            {
                sessions.push_back(std::make_unique<Database>(folderName));
                std::cout << "Loaded session: " << folderName << '\n';
            }
            catch (const std::exception &e)
            {
                std::cerr << "Failed to load session '" << folderName
                          << "': " << e.what() << '\n';
            }
        }
    }

    // if (!sessions.empty())
    //     currentIndex = 0;
    // else
    //     std::cout << "[Info] No valid save sessions found. You can create one from the menu.\n";
}

std::vector<std::unique_ptr<Database>> &GameSessionManager::getSessions()
{
    return sessions;
}