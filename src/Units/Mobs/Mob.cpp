
#include "Units/Mobs/Mob.hpp"
#include "Database/Database.hpp"

//============================= Mob ===================================

Mob::Mob(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : Unit(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack)
{
    this->skillingProbability = skillingProbability;
    this->adjustByLevel();
    // initialize skill
    Skill mobHeal("MHL", "Mob heal", 15, 0, this->getCurrentHealth() * 0.2, 1.0, false, true); // heal = mines damage
    // pushback ke unit
    this->skills.push_back(mobHeal);
}

Mob::Mob(const Mob &other) : Unit(other)
{
    this->skillingProbability = other.skillingProbability;
}

Mob &Mob::operator=(const Mob &other)
{
    if (this != &other)
    {
        Unit::operator=(other);

        this->skillingProbability = other.skillingProbability;
    }
    return *this;
}

Mob::~Mob()
{
    // same
}

int Mob::getExpReward() const
{
    return this->expReward;
}

float Mob::getskillingProbability() const
{
    return this->skillingProbability;
}

std::vector<Item *> Mob::getRewardList() const
{
    return this->rewardList;
}

void Mob::adjustByLevel()
{
    int lvl = this->level;
    this->adjustAttributeByLevel(lvl);
    this->getStats().adjustStatsByLevel(lvl);
}

Skill Mob::chooseHealingSkill()
{
    const auto &skills = getSkills();
    std::vector<Skill> healingSkills;

    for (const Skill &skill : skills)
    {
        if (skill.getIsSelf() && skill.getDamage() < 0)
        {
            healingSkills.push_back(skill);
        }
    }

    if (!healingSkills.empty())
    {
        return Random::RandomVector(healingSkills);
    }

    return Skill("DEFAULT", "Attack", 0, 0, 10, 0.0f, false, false);
}
Skill Mob::chooseDamageSkill()
{
    const auto &skills = getSkills();
    std::vector<Skill> usable;

    // std::cout << "[DEBUG] Mob has " << skills.size() << " total skills.\n";
    // std::cout << "[DEBUG] Current mana: " << this->getCurrentMana() << "\n";

    for (const Skill &skill : skills)
    {
        // std::cout << "[DEBUG] Checking skill: " << skill.getName()
        //           << " | Damage: " << skill.getDamage()
        //           << " | ManaCost: " << skill.getManaCost()
        //           << " | isSelf: " << (skill.getIsSelf() ? "true" : "false") << "\n";

        if (skill.getName() != "Mob heal")
        {
            // std::cout << "[DEBUG] Chose skill: " << skill.getName() << "\n";
            return skill;
        }
    }

    if (!usable.empty())
    {
        // std::cout << "[DEBUG] All valid skills are 'Mob heal', using it anyway.\n";
        return usable.front(); // fallback to Mob heal if nothing else found
    }

    // std::cout << "[DEBUG] No usable skills found. Using fallback attack.\n";
    return Skill("DEFAULT", "Attack", 0, 0, 10, 0.0f, false, false);
}

//============================= Basic Mob ===================================

BasicMob::BasicMob(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : Mob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, skillingProbability)
{
    this->expReward = this->generateEXP();
    this->goldReward = this->generateGold();
}

BasicMob::BasicMob(const BasicMob &other) : Mob(other)
{
    // this->rewardList = this->generateLoot(); // otw
    this->expReward = this->generateEXP();
}

BasicMob &BasicMob::operator=(const BasicMob &other)
{
    // this->rewardList = this->generateLoot(); // otw
    Mob::operator=(other);
    this->expReward = this->generateEXP();
    return *this;
}

BasicMob::~BasicMob()
{
    // same
}

std::string BasicMob::getType()
{
    return "BasicMob";
}

int BasicMob::generateEXP()
{
    return Random::RandomRange(this->getLevel() * 8, this->getLevel() * 10); // random dari level*8 sampai level*10
}

int BasicMob::generateGold()
{
    int baseExp = generateEXP();
    return Random::RandomRange(static_cast<int>(baseExp * 0.1), static_cast<int>(baseExp * 0.15));
}

void BasicMob::generateLoot(Database &database)
{
    std::vector<MobLoot *> mobLootConfig = database.getMobLoots();
    int lootAmount = 5; // <<Ubah>>
    std::string mobType = this->getType();

    int first_index = 0;
    while (mobLootConfig.at(first_index)->getName() != mobType)
    {
        first_index++;
    }

    int last_index = first_index;
    while (last_index != mobLootConfig.size() - 1 && mobLootConfig.at(last_index)->getName() == mobType)
    {
        last_index++;
    }

    for (int i = 0; i < lootAmount; i++)
    {
        float cummulative_chance = 0.0;
        float dropQualityChance = Random::RandomRange(0.0, 100.0);

        for (int j = first_index; j <= last_index; j++)
        {
            if (dropQualityChance > cummulative_chance)
            {
                cummulative_chance += mobLootConfig.at(j)->getChance();
            }
            else
            {
                Item *reward = database.getItemById(mobLootConfig.at(j)->getItemID());
                this->rewardList.push_back(reward);
                break;
            }
        }
    }
}

//============================= Boss Mob ===================================

BossMob::BossMob(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack, float skillingProbability) : Mob(name, level, currentHealth, maxHealth, healthRegen, currentMana, maxMana, manaRegen, stats, baseAttack, skillingProbability)
{
    // this->rewardList = this->generateLoot(); // otw
    this->expReward = this->generateEXP();
    this->goldReward = this->generateGold();
    this->rageBufferApplied = false;
}

BossMob::BossMob(const BossMob &other) : Mob(other)
{
    // this->rewardList = this->generateLoot(); // otw
    this->expReward = this->generateEXP();
    this->rageBufferApplied = other.rageBufferApplied;
}

BossMob &BossMob::operator=(const BossMob &other)
{
    // this->rewardList = this->generateLoot(); // otw
    this->expReward = this->generateEXP();
    Mob::operator=(other);
    this->rageBufferApplied = other.rageBufferApplied;
    return *this;
}

BossMob::~BossMob()
{
    // same
}

bool BossMob::getRageBufferApplied()
{
    return this->rageBufferApplied;
}

void BossMob::setRageBufferApplied(bool status)
{
    this->rageBufferApplied = status;
}

int BossMob::generateEXP()
{
    return Random::RandomRange(this->getLevel() * 80, this->getLevel() * 100); // random dari level*80 sampai level*100
}

int BossMob::generateGold()
{
    int baseExp = generateEXP();
    return Random::RandomRange(static_cast<int>(baseExp * 0.2), static_cast<int>(baseExp * 0.3));
}

std::string BossMob::getType()
{
    return "BossMob";
}

void BossMob::generateLoot(Database &database)
{
    std::vector<MobLoot *> mobLootConfig = database.getMobLoots();
    int lootAmount = 2; // <<Ubah>>
    std::string mobType = this->getType();

    int first_index = 0;
    while (mobLootConfig.at(first_index)->getName() != mobType)
    {
        first_index++;
    }

    int last_index = first_index;
    while (last_index != mobLootConfig.size() - 1 && mobLootConfig.at(last_index)->getName() == mobType)
    {
        last_index++;
    }

    for (int i = 0; i < lootAmount; i++)
    {
        float cummulative_chance = 0.0;
        float dropQualityChance = Random::RandomRange(0.0, 100.0);

        for (int j = first_index; j <= last_index; j++)
        {
            if (dropQualityChance > cummulative_chance)
            {
                cummulative_chance += mobLootConfig.at(j)->getChance();
            }
            else
            {
                Item *reward = database.getItemById(mobLootConfig.at(j)->getItemID());
                this->rewardList.push_back(reward);
                break;
            }
        }
    }
}

void BossMob::takeDamage(int dmg, Dialog &dialog)
{
    Unit::takeDamage(dmg, dialog); // do normal damage
    if (!rageBufferApplied && getCurrentHealth() <= getMaxHealth() * 0.2)
    {
        rageBufferApplied = true;

        // Multiply all relevant stats
        stats.multiplyAllStats(1.5f);
        dialog.push(name + " has entered a RAGE state! All stats increased drastically!");
    }
}