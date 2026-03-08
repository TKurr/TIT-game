#include "CoreClasses/Skills/SkillTree.hpp"
#include "Units/Characters/Character.hpp"
#include <queue>
#include <functional>
SkillNode::SkillNode(const Skill &skill) : skill(skill), unlocked(false), parent(nullptr) {}

void SkillNode::addChild(SkillNode *child)
{
    child->parent = this;
    children.push_back(child);
}

bool SkillNode::isFullyUnlocked() const
{
    return unlocked;
}

void SkillNode::unlock()
{
    unlocked = true;
}

SkillTree::SkillTree(const Skill &rootSkill)
{
    root = new SkillNode(rootSkill);
    skillMap[rootSkill.getId()] = root;

    root->unlocked = true;
}

void SkillTree::addSkillPath(const string &parentId, const Skill &childSkill)
{
    SkillNode *parentNode = findSkill(parentId);
    if (parentNode)
    {
        if (skillMap.find(childSkill.getId()) == skillMap.end())
        {
            SkillNode *childNode = new SkillNode(childSkill);
            parentNode->addChild(childNode);
            skillMap[childSkill.getId()] = childNode;
            childNode->depth = parentNode->depth + 1;
        }
    }
}

SkillNode *SkillTree::findSkill(const string &id) const
{
    auto it = skillMap.find(id);
    if (it != skillMap.end())
    {
        return it->second;
    }
    return nullptr;
}

SkillNode *SkillTree::getRoot() const
{
    return root;
}

// Testing
void SkillTree::printTree(SkillNode *node, int depth) const
{
    if (node == nullptr)
        return;

    for (int i = 0; i < depth; ++i)
        cout << "  ";
    cout << "- " << node->skill.getName() << (node->unlocked ? " [Unlocked]" : "") << endl;

    for (auto child : node->children)
    {
        printTree(child, depth + 1);
    }
}

// skill yang bisa digunakan karakter
std::vector<Skill> SkillTree::getCurrentSkills() const
{
    std::vector<Skill> result;

    auto dfs = [&](SkillNode *node, const auto &dfs_ref) -> void
    {
        if (!node)
            return;

        if (node->getUnlocked())
        {
            if (node->getChildren().empty())
            {
                result.push_back(node->skill);
            }
            else
            {
                bool atLeastOneLocked = false;
                for (auto child : node->getChildren())
                {
                    if (!child->getUnlocked())
                    {
                        atLeastOneLocked = true;
                        break;
                    }
                }
                if (atLeastOneLocked)
                {
                    result.push_back(node->skill);
                }
            }
        }

        for (auto child : node->getChildren())
        {
            dfs_ref(child, dfs_ref);
        }
    };

    dfs(root, dfs);
    return result;
}

std::vector<Skill> SkillTree::getAllSkills() const
{
    std::vector<Skill> result;
    std::vector<SkillNode *> stack;

    if (root)
    {
        stack.push_back(root);
    }

    while (!stack.empty())
    {
        SkillNode *node = stack.back();
        stack.pop_back();

        result.push_back(node->skill);

        for (auto child : node->children)
        {
            stack.push_back(child);
        }
    }

    return result;
}

bool SkillNode::getUnlocked()
{
    return this->unlocked;
}

Skill *SkillNode::getSkill()
{
    return &this->skill;
}

SkillNode *SkillNode::getParent()
{
    return this->parent;
}

void SkillNode::setUnlocked(bool unlock)
{
    this->unlocked = unlock;
}

int SkillNode::getDepth()
{
    return depth;
}

bool SkillTree::unlockSkill(const string &skillId, Character *character)
{
    SkillNode *node = this->findSkill(skillId);
    if (!node || node->getUnlocked())
    {
        return false;
    }

    if (character->getMastery() < node->getSkill()->getMasteryCost())
    {
        return false;
    }

    if (node->getParent() && !node->getParent()->getUnlocked())
    {
        return false;
    }

    node->setUnlocked(true);

    int remainingMastery = character->getMastery() - node->getSkill()->getMasteryCost();
    character->setMastery(remainingMastery);

    return true;
}

void SkillTree::resetTree(Character *character)
{
    if (character)
    {
        character->setMastery(0);
    }

    SkillNode *root = this->getRoot();
    if (!root)
    {
        return;
    }

    std::queue<SkillNode *> q;
    q.push(root);

    while (!q.empty())
    {
        SkillNode *current = q.front();
        q.pop();

        if (current == root)
        {
            current->setUnlocked(true);
        }
        else
        {
            current->setUnlocked(false);
        }

        for (auto child : current->getChildren())
        {
            q.push(child);
        }
    }
}

const vector<SkillNode *> &SkillNode::getChildren() const
{
    return children;
}

bool SkillNode::isAllChildrenUnlocked() const
{
    for (SkillNode *child : children)
    {
        if (!child->unlocked)
        {
            return false;
        }
    }
    return true;
}

std::vector<Skill> SkillTree::findActiveSkills()
{
    std::vector<Skill> result;
    collectActiveSkills(this->getRoot(), result);
    return result;
}

void SkillTree::collectActiveSkills(SkillNode *node, std::vector<Skill> &result)
{
    if (!node)
        return;

    if (node->getUnlocked())
    {
        const auto &children = node->getChildren();

        if (children.empty())
        {
            result.push_back(*node->getSkill());
        }
        else
        {
            bool allChildrenUnlocked = true;
            for (SkillNode *child : children)
            {
                if (!child->getUnlocked())
                {
                    allChildrenUnlocked = false;
                    break;
                }
            }

            if (!allChildrenUnlocked)
            {
                result.push_back(*node->getSkill());
            }
        }
    }

    for (SkillNode *child : node->getChildren())
    {
        collectActiveSkills(child, result);
    }
}

SkillNode::~SkillNode()
{
    for (SkillNode *child : children)
    {
        delete child;
    }
}

SkillTree::~SkillTree()
{
    delete root;
}

SkillTree *SkillTree::createFighterSkillTree()
{
    Effect *effectBurnFlame = new BurnEffect("Burn", "Cause a burning effect next turn for a certain time", 1, false, true, 5);
    Effect *effectBurnFlame2 = new BurnEffect("Burn 2", "Cause a burning effect next turn for a certain time", 2, false, true, 10);
    Effect *effectBurnAtomic = new BurnEffect("Burn", "Cause a burning effect next turn for a certain time (atomic)", 1, false, true, 20);
    Effect *effectBurnAtomic2 = new BurnEffect("Burn 2", "Cause a burning effect next turn for a certain time (atomic)", 2, false, true, 30);
    Effect *effectStun = new StunEffect("Stun", "Cause a stun effect next turn for a certain time", 2, false, false, 0);
    Effect *effectStun2 = new StunEffect("Stun 2", "Cause a stun effect next turn for a certain time", 3, false, false, 0);
    Effect *DefenseUp = new ModifyDefenseEffect("Defense Up", "Increase defense for a certain time", 2, false, true, 1.5f);
    Effect *DefenseUp2 = new ModifyDefenseEffect("Defense Up 2", "Increase defense for a certain time", 3, false, true, 2.0f);

    Skill flamingStrike("FS1", "Flaming Strike", 20, 1, 20, 0.4, false, false);
    Skill flamingStrike2("FS2", "Flaming Strike 2", 20, 2, 30, 0.7, false, false);
    flamingStrike.addEffect(effectBurnFlame);
    flamingStrike2.addEffect(effectBurnFlame2);

    Skill sweepStrike("SS1", "Sweep Strike", 25, 2, 40, 0, true, false);
    Skill sweepStrike2("SS2", "Sweep Strike 2", 25, 4, 50, 0, true, false);

    Skill atomicSlash("AS1", "Atomic Slash", 35, 5, 65, 0.7, true, false);
    Skill atomicSlash2("AS2", "Atomic Slash 2", 35, 7, 80, 1, true, false);
    atomicSlash.addEffect(effectBurnAtomic);
    atomicSlash2.addEffect(effectBurnAtomic2);

    Skill stunStrike("ST1", "Stun Strike", 25, 2, 35, 0.5, false, false);
    Skill stunStrike2("ST2", "Stun Strike 2", 25, 4, 45, 1, false, false);
    stunStrike.addEffect(effectStun);
    stunStrike.addEffect(effectStun2);

    Skill guardPoint("GR1", "Guard Point", 40, 5, 0, 0.7, false, true);
    Skill guardPoint2("GR2", "Guard Point 2", 60, 8, 0, 1, false, true);
    guardPoint.addEffect(DefenseUp);
    guardPoint2.addEffect(DefenseUp2);

    SkillTree *tree = new SkillTree(flamingStrike);
    tree->addSkillPath("FS1", flamingStrike2);
    tree->addSkillPath("FS2", sweepStrike);
    tree->addSkillPath("SS1", sweepStrike2);
    tree->addSkillPath("SS2", atomicSlash);
    tree->addSkillPath("AS1", atomicSlash2);

    tree->addSkillPath("FS2", stunStrike);
    tree->addSkillPath("ST1", stunStrike2);
    tree->addSkillPath("ST2", guardPoint);
    tree->addSkillPath("GR1", guardPoint2);

    return tree;
}

SkillTree *SkillTree::createAssassinSkillTree()
{
    Effect *poison = new PoisonEffect("Poison", "Poisons the target over time", 2, false, true, 0.03);
    Effect *blind1 = new BlindEffect("Blind", "Reduces enemy accuracy", 2, false, false, 0);
    Effect *blind2 = new BlindEffect("Blind", "Reduces enemy accuracy more", 3, false, false, 0);
    Effect *crit1 = new CriticalDamageBoost("Critical Damage 1", "Increases critical damage", 2, false, true, 0.5f);
    Effect *crit2 = new CriticalDamageBoost("Critical Damage 2", "Greatly increases critical damage", 3, false, true, 1.0f);
    Effect *agiBoost = new ModifyAgilityEffect("God's Luck", "Increases agility", 3, false, true, 1.5f);

    Skill poisonDagger("PD1", "Poison Dagger", 10, 2, 15, 0.3f, false, false);
    poisonDagger.addEffect(poison);

    Skill critStrike1("CS1", "Critical Strike 1", 15, 3, 25, 0.5f, false, false);
    critStrike1.addEffect(crit1);

    Skill critStrike2("CS2", "Critical Strike 2", 20, 4, 35, 0.8f, false, false);
    critStrike2.addEffect(crit2);

    Skill dustThrow1("DT1", "Dust Throw", 10, 2, 0, 0.6f, false, false);
    dustThrow1.addEffect(blind1);

    Skill dustThrow2("DT2", "Dust Throw 2", 15, 3, 0, 0.9f, false, false);
    dustThrow2.addEffect(blind2);

    Skill smokeScreen("SSM", "Smoke Screen", 25, 4, 0, 0.8f, true, false);
    smokeScreen.addEffect(blind2);

    Skill godsLuck("GLK", "God's Luck", 30, 5, 0, 1.0f, false, true);
    godsLuck.addEffect(agiBoost);

    SkillTree *tree = new SkillTree(poisonDagger);
    tree->addSkillPath("PD1", critStrike1);
    tree->addSkillPath("CS1", critStrike2);
    tree->addSkillPath("PD1", dustThrow1);
    tree->addSkillPath("DT1", dustThrow2);
    tree->addSkillPath("DT2", smokeScreen);
    tree->addSkillPath("SSM", godsLuck);

    return tree;
}

SkillTree *SkillTree::createMageSkillTree()
{
    Effect *burn1 = new BurnEffect("Burn", "Applies burn damage over time", 2, false, false, 5);
    Effect *burn2 = new BurnEffect("Burn+", "Strong burn damage over time", 3, false, false, 10);
    Effect *stun1 = new StunEffect("Stun", "Stuns the enemy", 1, false, false, 0);
    Effect *stun2 = new StunEffect("Stun+", "Stuns enemies with higher chance", 2, false, false, 0);
    Effect *defUp = new ModifyDefenseEffect("Mage Armor", "Increases defense", 3, false, true, 1.5f);

    Skill thunderWave("TW", "Thunder Wave", 20, 2, 30, 0.0f, true, false);

    Skill fireBolt1("FB1", "Fire Bolt 1", 15, 1, 20, 0.5f, false, false);
    fireBolt1.addEffect(burn1);

    Skill fireBolt2("FB2", "Fire Bolt 2", 20, 2, 30, 0.7f, false, false);
    fireBolt2.addEffect(burn2);

    Skill firestorm1("FS1", "Firestorm 1", 30, 3, 35, 0.6f, true, false);
    firestorm1.addEffect(burn1);

    Skill firestorm2("FS2", "Firestorm 2", 35, 4, 45, 0.8f, true, false);

    Skill meteorShower("MS", "Meteor Shower", 50, 6, 70, 0.9f, true, false);
    meteorShower.addEffect(burn2);

    Skill mageArmor("MA", "Mage Armor", 25, 2, 0, 1.0f, false, true);
    mageArmor.addEffect(defUp);

    Skill mindSliver1("MSL1", "Mind Sliver 1", 15, 2, 15, 0.5f, false, false);
    mindSliver1.addEffect(stun1);

    Skill mindSliver2("MSL2", "Mind Sliver 2", 20, 3, 25, 0.6f, false, false);
    mindSliver2.addEffect(stun2);

    Skill mindBlast1("MBL1", "Mind Blast 1", 30, 3, 30, 0.5f, true, false);
    mindBlast1.addEffect(stun1);

    Skill mindBlast2("MBL2", "Mind Blast 2", 35, 5, 40, 0.7f, true, false);
    mindBlast2.addEffect(stun2);

    Skill mindBreak("MB", "Mind Break", 45, 5, 90, 0.0f, false, false);

    Skill blackHole("BH", "Black Hole", 40, 6, 70, 0.0f, true, false);

    SkillTree *tree = new SkillTree(thunderWave);
    tree->addSkillPath("TW", fireBolt1);
    tree->addSkillPath("FB1", fireBolt2);
    tree->addSkillPath("FB2", firestorm1);
    tree->addSkillPath("FS1", firestorm2);
    tree->addSkillPath("FS2", meteorShower);

    tree->addSkillPath("FS1", mageArmor);

    tree->addSkillPath("TW", mindSliver1);
    tree->addSkillPath("MSL1", mindSliver2);
    tree->addSkillPath("MSL2", mindBlast1);
    tree->addSkillPath("MBL1", mindBlast2);
    tree->addSkillPath("MBL2", mindBreak);
    tree->addSkillPath("MBL2", blackHole);

    return tree;
}

SkillTree *SkillTree::createNecromancerSkillTree()
{
    Effect *modStr0 = new ModifyStrengthEffect("Dominate", "Reduces enemy strength to 0", 3, false, false, 0.0f);
    Effect *sleep1 = new SleepEffect("Sleep", "Puts enemy to sleep", 2, false, false, 0);
    Effect *sleep2 = new SleepEffect("Deep Sleep", "Longer sleep", 3, false, false, 0);
    Effect *confuse1 = new ConfusedEffect("Confuse", "Confuses target", 2, false, false, 0);
    Effect *confuse2 = new ConfusedEffect("Greater Confuse", "More effective confusion", 3, false, false, 0);
    Effect *confuseAoE = new ConfusedEffect("Mass Hysteria", "Confuses all enemies", 3, false, false, 0);
    Effect *poison1 = new PoisonEffect("Poison Cloud", "Damages over time", 2, false, true, 0.05);
    Effect *poison2 = new PoisonEffect("Toxic Nightmare", "Heavier AoE poison", 3, false, true, 0.10);
    Effect *summon1 = new SummonChanceBoost("Myrkul's Favor", "Increases summon chance", 3, false, true, 0.2f);
    Effect *summon2 = new SummonChanceBoost("Myrkul's Blessing", "Greatly increases summon chance", 3, false, true, 0.35f);

    Skill dominate("DOM", "Dominate", 10, 2, 0, 1.0f, false, false);
    dominate.addEffect(modStr0);

    Skill sleep("SLP1", "Sleep", 10, 2, 0, 0.8f, false, false);
    sleep.addEffect(sleep1);

    Skill sleep2Skill("SLP2", "Sleep II", 15, 3, 0, 1.0f, false, false);
    sleep2Skill.addEffect(sleep2);

    Skill absoluteCinema("CIN", "Absolute Cinema", 30, 5, 0, 1.0f, true, false);
    absoluteCinema.addEffect(sleep2);

    Skill absoluteNightmare("AN1", "Absolute Nightmare", 35, 6, 10, 1.0f, true, false);
    absoluteNightmare.addEffect(poison1);

    Skill absoluteNightmare2("AN2", "Absolute Nightmare II", 40, 7, 20, 1.0f, true, false);
    absoluteNightmare2.addEffect(poison2);

    Skill myrkulsFavor("MYR1", "Myrkul's Favor", 20, 3, 0, 1.0f, false, true);
    myrkulsFavor.addEffect(summon1);

    Skill myrkulsFavor2("MYR2", "Myrkul's Blessing", 25, 4, 0, 1.0f, false, true);
    myrkulsFavor2.addEffect(summon2);

    Skill confuse("CFS1", "Confuse", 15, 2, 0, 0.8f, false, false);
    confuse.addEffect(confuse1);

    Skill confuse2Skill("CFS2", "Confuse II", 20, 3, 0, 1.0f, false, false);
    confuse2Skill.addEffect(confuse2);

    Skill massHysteria("MASS", "Mass Hysteria", 30, 5, 0, 1.0f, true, false);
    massHysteria.addEffect(confuseAoE);

    SkillTree *tree = new SkillTree(dominate);
    tree->addSkillPath("DOM", sleep);
    tree->addSkillPath("SLP1", sleep2Skill);
    tree->addSkillPath("SLP2", absoluteCinema);
    tree->addSkillPath("CIN", absoluteNightmare);
    tree->addSkillPath("AN1", absoluteNightmare2);

    tree->addSkillPath("DOM", myrkulsFavor);
    tree->addSkillPath("MYR1", myrkulsFavor2);

    tree->addSkillPath("DOM", confuse);
    tree->addSkillPath("CFS1", confuse2Skill);
    tree->addSkillPath("CFS2", massHysteria);

    return tree;
}

SkillTree *SkillTree::createBerserkerSkillTree()
{
    // === Effects ===
    Effect *stun = new StunEffect("Stun", "Stuns the enemy", 1, false, false, 0);
    Effect *aoeStun = new StunEffect("AOE Stun", "Stuns all enemies", 1, false, false, 0);
    Effect *defUp = new ModifyDefenseEffect("Defense Up", "Increases defense", 2, false, true, 1.5f);
    Effect *defUp2 = new ModifyDefenseEffect("Defense Up 2", "Increases defense greatly", 3, false, true, 2.0f);
    Effect *immunity = new ImmunityEffect("IDGAF", "Immune to all damage temporarily", 2, false, false, 0);
    Effect *reflect = new ReflectEffect("Reflect", "Reflects damage back", 2, false, false, 0);

    // === Skills ===
    Skill pommelStrike("PS1", "Pommel Strike", 10, 1, 15, 0.6f, false, false);
    pommelStrike.addEffect(stun);

    Skill hulkSmash("HS1", "Hulk Smash", 20, 2, 25, 0.0f, true, false);
    Skill hulkSmash2("HS2", "Hulk Smash 2", 30, 3, 40, 0.0f, true, false);

    Skill rhinoCharge("RC1", "Rhino Charge", 35, 4, 60, 0.0f, false, false);
    Skill rhinoCharge2("RC2", "Rhino Charge 2", 40, 5, 75, 0.0f, false, false);

    Skill boulderThrow("BT1", "Boulder Throw", 30, 3, 30, 0.4f, true, false);
    boulderThrow.addEffect(aoeStun);

    Skill boulderThrow2("BT2", "Boulder Throw 2", 40, 5, 40, 0.6f, true, false);
    boulderThrow2.addEffect(aoeStun);

    Skill fierySkin("FS1", "Fiery Skin", 25, 2, 0, 0.0f, false, true);
    fierySkin.addEffect(defUp);

    Skill fierySkin2("FS2", "Fiery Skin 2", 30, 4, 0, 0.0f, false, true);
    fierySkin2.addEffect(defUp2);

    Skill idgaf("IDG", "IDGAF", 35, 5, 0, 1.0f, false, true);
    idgaf.addEffect(immunity);

    Skill chungusBody("CB1", "Chungus Body", 35, 6, 0, 1.0f, false, true);
    chungusBody.addEffect(reflect);

    // === Tree Construction ===
    SkillTree *tree = new SkillTree(pommelStrike);
    tree->addSkillPath("PS1", hulkSmash);
    tree->addSkillPath("HS1", hulkSmash2);
    tree->addSkillPath("HS2", rhinoCharge);
    tree->addSkillPath("RC1", rhinoCharge2);
    tree->addSkillPath("HS2", boulderThrow);
    tree->addSkillPath("BT1", boulderThrow2);
    tree->addSkillPath("HS1", fierySkin);
    tree->addSkillPath("FS1", fierySkin2);
    tree->addSkillPath("FS2", idgaf);
    tree->addSkillPath("IDG", chungusBody);

    return tree;
}

std::vector<Skill> SkillTree::getUnlockedSkills() const
{
    std::vector<Skill> result;
    if (!root)
        return result;

    std::vector<SkillNode *> stack;
    stack.push_back(root);

    while (!stack.empty())
    {
        SkillNode *node = stack.back();
        stack.pop_back();

        if (node->getUnlocked())
        {
            result.push_back(*node->getSkill());
        }
        for (SkillNode *child : node->getChildren())
        {
            stack.push_back(child);
        }
    }
    return result;
}