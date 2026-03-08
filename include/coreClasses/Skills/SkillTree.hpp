#pragma once

#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include "CoreClasses/Skills/Skill.hpp"
#include "CoreClasses/Effects/Effect.hpp"
#include "CoreClasses/Effects/BattleEffect.hpp"
#include "CoreClasses/Effects/AttributeEffect.hpp"
#include "CoreClasses/Effects/StatsEffect.hpp"

#include "Exception.hpp"

using namespace std;

class Character;

class SkillNode
{
private:
    int depth = 0;
    Skill skill;
    bool unlocked;
    SkillNode *parent;
    vector<SkillNode *> children;
    friend class SkillTree;

public:
    SkillNode(const Skill &skill);

    void addChild(SkillNode *child);
    bool isFullyUnlocked() const;
    void unlock();
    bool getUnlocked();
    Skill *getSkill();
    SkillNode *getParent();
    void setUnlocked(bool unlocked);
    int getDepth();

    // --- Add this:
    const vector<SkillNode *> &getChildren() const;
    bool isAllChildrenUnlocked() const;
    ~SkillNode();
};

class SkillTree
{
private:
    SkillNode *root;
    map<string, SkillNode *> skillMap;

public:
    SkillTree(const Skill &rootSkill);
    void addSkillPath(const string &parentId, const Skill &childSkill);
    void removeParent(SkillNode *parent);
    SkillNode *findSkill(const string &id) const;

    void printTree(SkillNode *node, int depth = 0) const;
    SkillNode *getRoot() const;

    std::vector<Skill> getCurrentSkills() const;
    std::vector<Skill> getAllSkills() const;

    void resetTree(Character *character);
    bool unlockSkill(const string &skillId, Character *character);
    std::vector<Skill> findActiveSkills();
    void collectActiveSkills(SkillNode *node, std::vector<Skill> &result);

    ~SkillTree();

    static SkillTree *createFighterSkillTree();
    static SkillTree *createAssassinSkillTree();
    static SkillTree *createMageSkillTree();
    static SkillTree *createNecromancerSkillTree();
    static SkillTree *createBerserkerSkillTree();

    std::vector<Skill> getUnlockedSkills() const;
};
