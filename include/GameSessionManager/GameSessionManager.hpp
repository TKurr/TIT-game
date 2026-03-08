#pragma once

#include <vector>
#include <memory>
#include "Database/Database.hpp"

class GameSessionManager
{
private:
    std::vector<std::unique_ptr<Database>> sessions;
    int currentIndex = -1;

public:
    Database &createSession(Character *&chara);
    Database &createSessionFromConfig(const std::string &folderPath);
    void loadAllSessionsFrom(const std::string &baseFolderPath);

    Database *getCurrentSession();
    bool hasActiveSession() const;
    void switchTo(int index);
    void deleteSession(int index);

    int sessionCount() const;
    int getCurrentIndex() const;
    std::vector<std::unique_ptr<Database>> &getSessions();
};
