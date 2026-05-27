#pragma once
#include <string>
#include <forward_list>

class Item {
protected:
    int id;
    std::string name;
    std::string type;
    int quantity;
    std::string description;
public:
    Item(int id, const std::string& name, const std::string& type, int quantity, const std::string& description);
    int getId() const;
    std::string getName() const;
    std::string getType() const;
    virtual ~Item() = default;
    virtual void print() const;
    void printName() const;
    void printNameId() const;
    virtual Item* clone() const = 0;
};

struct SkillRequirement {
    std::string skillName;
    int requiredLevel = 0;
};
struct CombatStats {
    int stab = 0;
    int slash = 0;
    int crush = 0;
    int magic = 0;
    int range = 0;
};
struct CombatBonus {
    int meleeStrength = 0;
    int rangedStrength = 0;
    int magicDamage = 0;
};

class Equipable : public Item {
public:
    Equipable(int id, const std::string& name, const std::string& type, int quantity, const std::string& description, const std::string& equips, const CombatStats& atk, const CombatStats& def,
        const CombatBonus& cmb, const std::forward_list<SkillRequirement>& skillReqs);
    virtual void print() const override;
    const std::string& getEquipSlot() const;
    Equipable* clone() const override;
    const std::forward_list<SkillRequirement>& getSkillRequirements() const;
    const CombatStats& getAttackBonus();
    const CombatStats& getDefenceBonus();
    const CombatBonus& getCombatBonus();
protected:
    std::string equipSlot;
    CombatStats attackBonus;
    CombatStats defenceBonus;
    CombatBonus combatBonus;
    std::forward_list<SkillRequirement> skillRequirements;
};

class Usable : public Item {
protected:
    int usesLeft;
public:
    Usable(int id, const std::string& name, const std::string& type, int quantity, const std::string& description, int ul);
    Usable* clone() const override;
};

class Food : public Usable {
protected:
    int hitPoints;
public:
    Food(int id, const std::string& name, const std::string& type, int quantity, const std::string& description, int ul, int hp);
    void print() const override;
    Food* clone() const override;
};

struct SkillBoost {
    std::string skill;
    double multiplier = 0.0;
    int summand = 0;
    int calculateBoost(int skillLevel) const;
};

class Potion : public Usable {
protected:
    SkillBoost boost;
public:
    Potion(int id, const std::string& name, const std::string& type, int quantity, const std::string& description, int usesl, const SkillBoost& bst);
    void print() const override;
    Potion* clone() const override;
};