#include <iostream>

class MobLoot
{
private:
    std::string name;
    std::string itemID;
    float chance;

public:
    MobLoot(std::string name, std::string itemID, float chance);
    std::string getName();
    std::string getItemID();
    float getChance();
};