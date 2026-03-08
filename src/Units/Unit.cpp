#include "Units/Unit.hpp"
#include "CoreClasses/Skills/Skill.hpp"
#include "CoreClasses/Effects/Effect.hpp"
#include "CoreClasses/Effects/AttributeEffect.hpp"
#include "CoreClasses/Effects/StatsEffect.hpp"
#include "CoreClasses/Effects/BattleEffect.hpp"
#include "RandomUtil.hpp"

//=============================== Constructor =================================

Unit::Unit(std::string name, int level, int currentHealth, int maxHealth, int healthRegen, int currentMana, int maxMana, int manaRegen, Stats stats, int baseAttack) // skill di implementasi di character dan mob
{
    this->name = name;
    this->level = level;
    this->currentHealth = currentHealth;
    this->maxHealth = maxHealth;
    this->healthRegen = healthRegen;
    this->currentMana = currentMana;
    this->maxMana = maxMana;
    this->manaRegen = manaRegen;
    this->stats = stats;
    this->baseAttack = baseAttack;
    this->additionalAttack = 0;
    this->additionalCritDamage = 0;
    this->additionalCritRate = 0;
    this->baseCritDamage = 0.1;
    this->baseCritRate = 0.05;
}

Unit::Unit(const Unit &other)
{
    this->name = other.name;
    this->level = other.level;
    this->currentHealth = other.currentHealth;
    this->maxHealth = other.maxHealth;
    this->healthRegen = other.healthRegen;
    this->currentMana = other.currentMana;
    this->maxMana = other.maxMana;
    this->manaRegen = other.manaRegen;
    this->stats = other.stats;
    this->baseAttack = other.baseAttack;
    this->additionalAttack = other.additionalAttack;
    for (auto it = other.skills.begin(); it != other.skills.end(); ++it)
    {
        this->skills.push_back(*it);
    }
    for (auto it = other.activeEffects.begin(); it != other.activeEffects.end(); ++it)
    {
        this->activeEffects.push_back(*it);
    }
    this->additionalCritDamage = other.additionalCritDamage;
    this->additionalCritRate = other.additionalCritRate;
    this->baseCritDamage = other.baseCritDamage;
    this->baseCritRate = other.baseCritRate;
}

Unit &Unit::operator=(const Unit &other)
{
    this->name = other.name;
    this->level = other.level;
    this->currentHealth = other.currentHealth;
    this->maxHealth = other.maxHealth;
    this->healthRegen = other.healthRegen;
    this->currentMana = other.currentMana;
    this->maxMana = other.maxMana;
    this->manaRegen = other.manaRegen;
    this->stats = other.stats;
    this->baseAttack = other.baseAttack;
    this->additionalAttack = other.additionalAttack;
    for (auto it = other.skills.begin(); it != other.skills.end(); ++it)
    {
        this->skills.push_back(*it);
    }
    for (auto it = other.activeEffects.begin(); it != other.activeEffects.end(); ++it)
    {
        this->activeEffects.push_back(*it);
    }
    this->additionalCritDamage = other.additionalCritDamage;
    this->additionalCritRate = other.additionalCritRate;
    this->baseCritDamage = other.baseCritDamage;
    this->baseCritRate = other.baseCritRate;
    return *this;
}

//=============================== Destructor =================================

Unit::~Unit()
{
    for (int i = 0; i < this->activeEffects.size(); i++)
    {
        delete this->activeEffects[i];
    }
}

//=============================== Getter =================================

std::string Unit::getName() const
{
    return this->name;
}

int Unit::getCurrentHealth() const
{
    return this->currentHealth;
}

int Unit::getMaxHealth() const
{
    return this->maxHealth;
}

int Unit::getHealthRegen() const
{
    return this->healthRegen;
}

int Unit::getCurrentMana() const
{
    return this->currentMana;
}

int Unit::getMaxMana() const
{
    return this->maxMana;
}

int Unit::getManaRegen() const
{
    return this->manaRegen;
}

Stats &Unit::getStats()
{
    return this->stats;
}

int Unit::getLevel() const
{
    return this->level;
}

int Unit::getBaseAttack() const
{
    return this->baseAttack;
}

int Unit::getAttack()
{
    return this->additionalAttack + this->baseAttack;
}

std::vector<Skill> &Unit::getSkills()
{
    return this->skills;
}

std::vector<Effect *> &Unit::getActiveEffects()
{
    return this->activeEffects;
}

float Unit::getBaseCritRate() const
{
    return this->baseCritRate;
}

float Unit::getBaseCritDamage() const
{
    return this->baseCritDamage;
}
float Unit::getCritRate() const
{
    return this->additionalCritRate + this->baseCritRate;
}
float Unit::getCritDamage() const
{
    return this->additionalCritDamage + this->baseCritDamage;
}

float Unit::getAdditionalCritRate() const
{
    return this->additionalCritRate;
}
float Unit::getAdditionalCritDamage() const
{
    return this->additionalCritDamage;
}

//=============================== Setter =================================

void Unit::setName(std::string name)
{
    this->name = name;
}

void Unit::setCurrentHealth(int currentHealth)
{
    this->currentHealth = currentHealth;
}

void Unit::setMaxHealth(int maxHealth)
{
    this->maxHealth = maxHealth;
}

void Unit::setHealthRegen(int healthRegen)
{
    this->healthRegen = healthRegen;
}

void Unit::setCurrentMana(int currentMana)
{
    this->currentMana = currentMana;
}

void Unit::setMaxMana(int maxmana)
{
    this->maxMana = maxmana;
}

void Unit::setManaRegen(int manaRegen)
{
    this->manaRegen = manaRegen;
}

void Unit::setStats(Stats stats)
{
    this->stats = stats;
}

void Unit::setLevel(int level)
{
    this->level = level;
}

void Unit::setBaseAttack(int baseAttack)
{
    this->baseAttack = baseAttack;
}

void Unit::addAdditionalAttack(int additionalDamage)
{
    this->additionalAttack += additionalDamage;
}

void Unit::subAdditionalAttack(int additionalDamage)
{
    this->additionalAttack -= additionalDamage;
}

void Unit::setBaseCritRate(float critRate)
{
    this->baseCritRate = critRate;
}

void Unit::setBaseCritDamage(float critDmg)
{
    this->baseCritDamage = critDmg;
}

void Unit::setAdditionalCritRate(float critRate)
{
    this->additionalCritRate = critRate;
}

void Unit::setAdditionalCritDamage(float critDamage)
{
    this->additionalCritDamage = critDamage;
}

//=============================== Essential Function =================================

void Unit::takeDamage(int dmg, Dialog &dialog)
{
    float reduction = this->stats.getDefense() / 100.0f;
    int mitigated = std::max(0, int(dmg * (1.0f - reduction)));
    mitigated = std::max(1, mitigated);
    this->currentHealth -= mitigated;
    dialog.push(name + " took " + std::to_string(mitigated) + " damage.");

    if (this->currentHealth < 0)
    {
        this->currentHealth = 0;
        dialog.push(name + " has died.");
    }
}

void Unit::heal(int hlt, Dialog &dialog)
{
    this->currentHealth += hlt;
    if (this->currentHealth > this->maxHealth)
        this->currentHealth = this->maxHealth;
    dialog.push(name + " healed for " + std::to_string(hlt) + ".");
}

void Unit::addSkill(Skill skill)
{
    this->skills.push_back(skill);
}

void Unit::addActiveEffect(Effect *effect, Dialog &dialog)
{
    if (!this->effectExist(effect))
    {
        Effect *ef = effect->clone();

        if (!ef)
        {
            // std::cerr << "[ERROR] Clone returned null!" << std::endl;
            return;
        }

        // std::cout << "[DEBUG] Cloned effect: " << ef->getName() << std::endl;
        this->activeEffects.push_back(ef);
        // std::cout << "[DEBUG] Cloned effect:2 " << ef->getName() << std::endl;

        ef->apply(this, dialog);
    }
    else
    {
        for (int i = 0; i < this->activeEffects.size(); i++)
        {
            if (effect->isSame(this->activeEffects.at(i)))
            {
                this->activeEffects.at(i)->resetRemainingDuration(this, dialog); // reset duration kalo effectnya udah adas
            }
        }
    }
}

void Unit::restoreMana(int mana, Dialog &dialog)
{
    this->currentMana += mana;
    if (this->currentMana > this->maxMana)
        this->currentMana = this->maxMana;
    dialog.push(name + " restored " + std::to_string(mana) + " mana.");
}

void Unit::removeEffect(Effect *effect, Dialog &dialog)
{
    int index = -1;
    for (int i = 0; i < this->activeEffects.size(); i++)
    {
        if (this->activeEffects.at(i)->isSame(effect))
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        return;
    }

    Effect *toRemove = this->activeEffects.at(index);
    toRemove->remove(this, dialog);

    this->activeEffects.erase(this->activeEffects.begin() + index);
}

void Unit::removeSkill(Skill skill)
{
    int index = -1;
    for (int i = 0; i < this->skills.size(); i++)
    {
        if (this->skills.at(i) == skill)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        return;
    }
    else
    {
        this->skills.erase(this->skills.begin() + index);
    }
}

// Action

void Unit::Attack(Unit *target, Dialog &dialog)
{
    if (target == nullptr)
    {
        dialog.push(name + " didn't hit anyone.");
        return;
    }

    Unit *tempTarget = target;
    bool hasReflect = false;

    for (Effect *e : target->getActiveEffects())
    {
        if (e->getType() == "reflect")
        {
            hasReflect = true;
            break;
        }
    }

    if (hasReflect)
    {
        dialog.push(target->getName() + " reflected the attack!");
        tempTarget = this;

        for (Effect *ae : this->getActiveEffects())
        {
            if (ae->getType() == "immunity")
            {
                dialog.push(name + " is immune to reflection!");
                return;
            }
        }
    }
    else
    {
        for (Effect *e : target->getActiveEffects())
        {
            std::string type = e->getType();

            if (type == "sleep")
            {
                target->removeEffect(e, dialog);
                dialog.push(target->getName() + " was woken up!");
            }
            else if (type == "immunity")
            {
                dialog.push(target->getName() + " is immune to attacks!");
                return;
            }
        }
    }

    bool isCrit = Random::RandomBool(this->getCritRate() / 100);
    int totalDamage = this->getAttack() + this->getStats().getStrength();
    totalDamage = (isCrit) ? totalDamage * (1 + this->getCritDamage()) : totalDamage;

    dialog.push(name + " attacks " + tempTarget->getName() + (isCrit ? " with a critical hit!" : "."));
    tempTarget->takeDamage(totalDamage, dialog);

    for (Effect *e : this->getActiveEffects())
    {
        if (e->getType() == "HealthStolen")
        {
            HealthStolenEffect *stealEffect = dynamic_cast<HealthStolenEffect *>(e);
            stealEffect->steal(this, tempTarget, dialog);
        }
    }
}

void Unit::UseSkill(Unit *target, Skill skill, Dialog &dialog)
{
    bool isSelf = skill.getIsSelf();

    this->currentMana -= skill.getManaCost();
    dialog.push(name + " used " + skill.getName() + ", costing " + std::to_string(skill.getManaCost()) + " MP. Remaining MP: " + std::to_string(this->currentMana));

    if (isSelf)
    {
        for (Effect *e : skill.getEffects())
        {
            this->addActiveEffect(e->clone(), dialog);
        }
        return;
    }

    if (target == nullptr)
    {
        dialog.push(name + " didn't hit anyone.");
        return;
    }

    Unit *tempTarget = target;
    bool hasReflect = false;

    for (Effect *e : target->getActiveEffects())
    {
        if (e->getType() == "reflect")
        {
            hasReflect = true;
            break;
        }
    }

    if (hasReflect)
    {
        dialog.push(target->getName() + " reflected the skill!");
        tempTarget = this;

        for (Effect *ae : this->getActiveEffects())
        {
            if (ae->getType() == "immunity")
            {
                dialog.push(name + " is immune to reflection!");
                return;
            }
        }
    }
    else
    {
        for (Effect *e : target->getActiveEffects())
        {
            std::string type = e->getType();

            if (type == "sleep")
            {
                target->removeEffect(e, dialog);
                dialog.push(target->getName() + " was woken up!");
            }
            else if (type == "immunity")
            {
                dialog.push(target->getName() + " is immune to skills!");
                return;
            }
        }
    }

    bool isCrit = Random::RandomBool(this->getCritRate() / 100);
    int totalDamage = skill.getDamage() + this->getAttack() + this->getStats().getStrength();
    totalDamage = (isCrit) ? totalDamage * (1 + this->getCritDamage()) : totalDamage;

    dialog.push(name + " used " + skill.getName() + " on " + tempTarget->getName() + (isCrit ? " with a critical hit!" : "."));
    tempTarget->takeDamage(totalDamage, dialog);

    if (Random::RandomBool(skill.getEffectChance()))
    {
        dialog.push("The skill applied additional effects!");
        for (Effect *e : skill.getEffects())
        {
            tempTarget->addActiveEffect(e, dialog);
        }
    }
}

//=============================== Reset =================================

void Unit::reset(Dialog &dialog)
{
    this->currentHealth = this->maxHealth;
    dialog.push(name + "'s health was fully restored.");

    this->currentMana = this->maxMana;
    dialog.push(name + "'s mana was fully restored.");

    // this->additionalAttack = 0;
    // this->additionalCritDamage = 0;
    // this->additionalCritRate = 0;
    // dialog.push(name + "'s temporary boosts were cleared.");

    int removedCount = 0;
    for (auto it = this->activeEffects.begin(); it != this->activeEffects.end();)
    {
        if ((*it)->getPermanent() == false)
        {
            removeEffect(*it, dialog);
            removedCount++;
        }
        else
        {
            ++it;
        }
    }

    if (removedCount > 0)
        dialog.push(name + " had " + std::to_string(removedCount) + " temporary effects removed.");

    this->activeEffects.shrink_to_fit();

    dialog.push("==== " + name + "'s Final Attributes and Stats ====");
    dialog.push("Level: " + std::to_string(level));
    dialog.push("Health: " + std::to_string(currentHealth) + "/" + std::to_string(maxHealth));
    dialog.push("Mana: " + std::to_string(currentMana) + "/" + std::to_string(maxMana));
    dialog.push("Health Regen: " + std::to_string(healthRegen));
    dialog.push("Mana Regen: " + std::to_string(manaRegen));
    dialog.push("Base Attack: " + std::to_string(baseAttack));
    dialog.push("Additional Attack: " + std::to_string(additionalAttack));
    dialog.push("Crit Rate: " + std::to_string(baseCritRate) + "% (+" + std::to_string(additionalCritRate) + "%)");
    dialog.push("Crit Damage: " + std::to_string(baseCritDamage) + "% (+" + std::to_string(additionalCritDamage) + "%)");

    const Stats &s = this->getStats();
    dialog.push("Base Strength: " + std::to_string(s.getBaseStrength()) + " (+" + std::to_string(s.getAdditionalStrength()) + ")");
    dialog.push("Base Agility: " + std::to_string(s.getBaseAgility()) + " (+" + std::to_string(s.getAdditionalAgility()) + ")");
    dialog.push("Base Intelligence: " + std::to_string(s.getBaseIntelligence()) + " (+" + std::to_string(s.getAdditionalIntelligence()) + ")");
    dialog.push("Base Defense: " + std::to_string(s.getBaseDefense()) + " (+" + std::to_string(s.getAdditionalDefense()) + ")");

    if (!activeEffects.empty())
    {
        dialog.push("Active Effects:");
        for (Effect *effect : activeEffects)
        {
            dialog.push("• " + effect->getName() + " (" + std::to_string(effect->getDuration()) + " turn(s) remaining)");
        }
    }
    else
    {
        dialog.push("No active effects.");
    }
    dialog.push("============================");
}

//=============================== State =================================

bool Unit::hasDied()
{
    return this->currentHealth <= 0;
}

//=============================== Finder =================================

bool Unit::effectExist(Effect *effect)
{ // find existance
    for (int i = 0; i < this->activeEffects.size(); i++)
    {
        if (effect->isSame(this->activeEffects.at(i)))
        {
            return true;
        }
    }
    return false;
}

bool Unit::skillExist(Skill skill)
{
    for (int i = 0; i < this->skills.size(); i++)
    {
        if (skill == this->skills.at(i))
        {
            return true;
        }
    }
    return false;
}

//=============================== Get Type =================================

std::string Unit::getType()
{
    return "Unit";
}

//=============================== Level UP =================================

void Unit::adjustAttributeByLevel(int lvl) // delta aincrease level
{
    this->maxHealth += (5 * lvl);  // <UBAH>
    this->manaRegen += (2 * lvl);  // <UBAH>
    this->maxMana += (2 * lvl);    // <UBAH>
    this->baseAttack += (4 * lvl); // <UBAH>
    this->baseCritDamage += (1 * lvl);
    this->baseCritRate += (1 * lvl);
}

Skill Unit::findSkill(const std::vector<Skill> &skills, const std::string &id)
{
    try
    {
        for (Skill skill : skills)
        {
            if (skill.getId() == id)
            {
                return skill; // returns a copy of the Skill
            }
        }
        throw SkillNotFoundInVector();
    }
    catch (SkillNotFoundInVector e)
    {
        std::cout << e.what() << std::endl;
        return Skill();
    }
}