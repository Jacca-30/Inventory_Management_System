#pragma once
#include <vector>
#include "Item.h"
class ItemLibrary;
class Inventory;

struct Skill {
    std::string skillName;
    int level = 0;
};
struct Equipment {
    std::string slotName;
    int minIdRange = 0;
    int maxIdRange = 0;
    int itemId = -1;
    bool occupied = false;
};

class Character {
private:
    std::string name;
    std::vector<Skill> skills;
    std::vector<Equipment> charEquipment;
    CombatStats attackBonus;
    CombatStats defenceBonus;
    CombatBonus combatBonus;
    Inventory* charInventory;
    ItemLibrary& library;
    void loadJsonFile(const std::string& path);
public:
    Character(const std::string& path, ItemLibrary& lib, Inventory* inv);
    ~Character();
    void outputChar() const;
    void chooseItemInv();
    void equipNavigation(std::string);
    void equip(Equipable* item);
    void unequip(const std::string slot);
    bool canEquipItem(int id);
    void navigate();
    void calculateStats(Equipable* item, int c);
};