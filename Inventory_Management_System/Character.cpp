#include "Character.h"
#include "ItemLibrary.h"
#include "Inventory.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <list>
#include <chrono>
#include <thread>
#include <conio.h>

using json = nlohmann::json;

Character::Character(const std::string& path, ItemLibrary& lib, Inventory* inv): charInventory(inv), library(lib){
	loadJsonFile(path);
}

Character::~Character() {
    delete charInventory;
}

void Character::loadJsonFile(const std::string& path){
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    json data;
    file >> data;

    name = data.value("name", "");
    for (auto& s : data["skills"]) {
        skills.push_back({
            s.value("skillName", ""),
            s.value("level", 0)
        });
    }
    for (auto& e : data["equipment"]) {
        Equipment eq;
        eq.slotName = e.value("slotName", "");
        eq.minIdRange = e.value("minIdRange", 0);
        eq.maxIdRange = e.value("maxIdRange", 0);
        eq.itemId = e.value("itemId", -1);
        eq.occupied = e.value("occupied", false);
        if (eq.occupied && eq.itemId != -1) {
            if (eq.itemId < eq.minIdRange || eq.itemId > eq.maxIdRange) {
                std::cout << "Item ID " << eq.itemId << " is not for the slot "
                << eq.slotName << "\n";
                eq.itemId = -1;
                eq.occupied = false;
            }
        }
        else if (!canEquipItem(eq.itemId) && eq.itemId != -1) {
            std::cout << "Character does not meet requirements for item "
            << eq.itemId << " in slot " << eq.slotName << "\n";
            eq.itemId = -1;
            eq.occupied = false;
        }
        charEquipment.push_back(eq);
    }
    attackBonus = {
        data["attackBonus"].value("stab", 0),
        data["attackBonus"].value("slash", 0),
        data["attackBonus"].value("crush", 0),
        data["attackBonus"].value("magic", 0),
        data["attackBonus"].value("range", 0)
    };
    defenceBonus = {
        data["defenceBonus"].value("stab", 0),
        data["defenceBonus"].value("slash", 0),
        data["defenceBonus"].value("crush", 0),
        data["defenceBonus"].value("magic", 0),
        data["defenceBonus"].value("range", 0)
    };
    combatBonus = {
        data["combatBonus"].value("meleeStrength", 0),
        data["combatBonus"].value("rangedStrength", 0),
        data["combatBonus"].value("magicDamage", 0)
    };
}

void Character::navigate() {
    std::cout << "[M] - Modify equipment, [Q] - Quit Character" << '\n';
    outputChar();
    char input;
    while (true) {
        input = _getch();
        switch (input) {
        case 'm':
        case 'M':
            chooseItemInv();
            break;
        case 'q':
        case 'Q':
            std::cout << "Quit Character.\n";
            return;
        }
        system("cls");
        std::cout << "[M] - Modify equipment, [Q] - Quit Character" << '\n';
        outputChar();
    }
}

void Character::calculateStats(Equipable* item, int c){
    const CombatStats& atk = item->getAttackBonus();
    const CombatStats& def = item->getDefenceBonus();
    const CombatBonus& cmb = item->getCombatBonus();
    attackBonus.crush += c * atk.crush;
    attackBonus.magic += c * atk.magic;
    attackBonus.range += c * atk.range;
    attackBonus.slash += c * atk.slash;
    attackBonus.stab += c * atk.stab;
    defenceBonus.crush += c * def.crush;
    defenceBonus.magic += c * def.magic;
    defenceBonus.range += c * def.range;
    defenceBonus.slash += c * def.slash;
    defenceBonus.stab += c * def.stab;
    combatBonus.magicDamage += c * cmb.magicDamage;
    combatBonus.meleeStrength += c * cmb.meleeStrength;
    combatBonus.rangedStrength += c * cmb.rangedStrength;
}

void Character::chooseItemInv() {
    char action;
    std::cout << "Choose action: [E] - Equip, [U] - Unequip" << '\n';
    action = _getch();
    if (action == 'E' || action == 'e') {
        char slot;
        std::cout << "Choose slot to modify:\n"
            << "[H] - Head, [B] - Body, [L] - Legs,\n"
            << "[F] - Feet, [N] - Neck, [R] - Ring, [W] - Weapon,\n"
            << "[S] - Shield, [G] - Gloves, [A] - Arrow, [C] - Cape.\n";
        slot = _getch();
        switch (slot) {
        case 'h':
        case 'H':
            equipNavigation("Head");
            break;
        case 'b':
        case 'B':
            equipNavigation("Body");
            break;
        case 'l':
        case 'L':
            equipNavigation("Legs");
            break;
        case 'f':
        case 'F':
            equipNavigation("Feet");
            break;
        case 'n':
        case 'N':
            equipNavigation("Neck");
            break;
        case 'r':
        case 'R':
            equipNavigation("Ring");
            break;
        case 'w':
        case 'W':
            equipNavigation("Weapon");
            break;
        case 's':
        case 'S':
            equipNavigation("Shield");
            break;
        case 'g':
        case 'G':
            equipNavigation("Gloves");
            break;
        case 'a':
        case 'A':
            equipNavigation("Arrow");
            break;
        case 'c':
        case 'C':
            equipNavigation("Cape");
            break;
        }
    }
    else if (action == 'U' || action == 'u') {
        char slot;
        std::cout << "Choose slot to modify:\n"
            << "[H] - Head, [B] - Body, [L] - Legs,\n"
            << "[F] - Feet, [N] - Neck, [R] - Ring, [W] - Weapon,\n"
            << "[S] - Shield, [G] - Gloves, [A] - Arrow, [C] - Cape.\n";
        slot = _getch();
        switch (slot) {
        case 'h':
        case 'H':
            unequip("Head");
            break;
        case 'b':
        case 'B':
            unequip("Body");
            break;
        case 'l':
        case 'L':
            unequip("Legs");
            break;
        case 'f':
        case 'F':
            unequip("Feet");
            break;
        case 'n':
        case 'N':
            unequip("Neck");
            break;
        case 'r':
        case 'R':
            unequip("Ring");
            break;
        case 'w':
        case 'W':
            unequip("Weapon");
            break;
        case 's':
        case 'S':
            unequip("Shield");
            break;
        case 'g':
        case 'G':
            unequip("Gloves");
            break;
        case 'a':
        case 'A':
            unequip("Arrow");
            break;
        case 'c':
        case 'C':
            unequip("Cape");
            break;
        }
    }
}

void Character::equipNavigation(std::string slot) {
    std::list<Item*>& inv = charInventory->getInventory();
    std::list<Equipable*> choices;
    for (auto& i : inv) {
        Equipable* eq = dynamic_cast<Equipable*>(i);
        if (eq != nullptr) {
            if (eq->getEquipSlot() == slot) {
                choices.push_back(eq);
            }
        }
    }
    if (choices.empty()) {
        std::cout << "No items to choose" << '\n';
        std::this_thread::sleep_for(std::chrono::seconds(2));
        return;
    }
    std::list<Equipable*>::iterator it = choices.begin();
    char input;
    std::cout << "Choose equipment for slot: [W] - Up, [S] - Down, [E] - Equip" << '\n';
    for (auto& i : choices) {
        if (i == *it)
            std::cout << '>';
        i->printName();
    }
    while (true) {
        input = _getch();
        switch (input) {
        case 'w':
        case 'W':
            if (it == choices.begin()) {
                it = std::prev(choices.end());
            }
            else {
                it = std::prev(it);
            }
            break;
        case 's':
        case 'S':
        {
            auto nextIt = std::next(it);
            if (nextIt != choices.end()) {
                it = nextIt;
            }
            else {
                it = choices.begin();
            }
            break;
        }
        case 'e':
        case 'E':
            if (!canEquipItem((*it)->getId())) {
                std::cout << "You can't equip this item: " << (*it)->getName() << '\n';
                std::this_thread::sleep_for(std::chrono::seconds(2));
                return;
            }
            equip(*it);
            return;
        }
        system("cls");
        std::cout << "Choose equipment for slot: [W] - Up, [S] - Down, [E] - Equip" << '\n';
        for (auto& i : choices) {
            if (i == *it)
                std::cout << '>';
            i->printName();
        }
    }
}

void Character::equip(Equipable* item){
    std::list<Item*>& inv = charInventory->getInventory();
    std::list<Item*>::iterator it = std::find(inv.begin(), inv.end(), item);
    if (it == inv.end()) {
        std::cout << "Item not found in inventory" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        return;
    }
    for (auto& i : charEquipment) {
        if (i.slotName == item->getEquipSlot()) {
            if (i.occupied == false) {
                i.itemId = item->getId();
                i.occupied = true;
                calculateStats(item,1);
                charInventory->setCurrItem(it);
                charInventory->deleteCurrItem();
            }
            else {
                std::cout << "Slot is occupied." << '\n';
                std::this_thread::sleep_for(std::chrono::seconds(2));
            }
        }
    }
}

void Character::unequip(const std::string slot) {
    for (auto& eq : charEquipment) {
        if(eq.slotName == slot){
            if (eq.occupied == true) {
                charInventory->addItem(eq.itemId);
                Item* oldEqBase = library.getItemById(eq.itemId);
                Equipable* oldEq = dynamic_cast<Equipable*>(oldEqBase);
                calculateStats(oldEq,-1);
                eq.occupied = false;
                eq.itemId = -1;
            }
            else {
                std::cout << "Slot is unoccupied." << '\n';
                std::this_thread::sleep_for(std::chrono::seconds(2));
            }
        }
    }
}

bool Character::canEquipItem(int id) {
    Item* baseItem = library.getItemById(id);
    if (baseItem == nullptr) {
        return false;
    }
    Equipable* equipItem = dynamic_cast<Equipable*>(baseItem);
    if (equipItem == nullptr) {
        return false;
    }
    for (const auto& req : equipItem->getSkillRequirements()) {
        bool requirementMet = false;
        for (const auto& skill : skills) {
            if (skill.skillName == req.skillName) {
                if (skill.level >= req.requiredLevel || skill.level == -1) {
                    requirementMet = true;
                }
                break;
            }
        }
        if (!requirementMet) 
            return false;
    }
    return true;
}

void Character::outputChar() const {
    std::cout << "Name: " << name << '\n';
    std::cout << "Skills:\n";
    for (const auto& skill : skills) {
        std::cout << "  " << skill.skillName << ": " << skill.level << '\n';
    }
    std::cout << "Equipment:\n";
    for (const auto& eq : charEquipment) {
        std::cout << "  Slot: " << eq.slotName
            << ", ItemID Range: [" << eq.minIdRange << "-" << eq.maxIdRange << "]"
            << ", Occupied: ";
        if (eq.occupied)
            std::cout << "Yes" << '\n';
        else
            std::cout << "No" << '\n';
        if (eq.itemId != -1)
            std::cout << "  Item ID: " << eq.itemId << '\n';
    }
    std::cout << "Attack Bonus: "
        << "Stab=" << attackBonus.stab << ", Slash=" << attackBonus.slash
        << ", Crush=" << attackBonus.crush << ", Magic=" << attackBonus.magic
        << ", Range=" << attackBonus.range << '\n';
    std::cout << "Defence Bonus: "
        << "Stab=" << defenceBonus.stab << ", Slash=" << defenceBonus.slash
        << ", Crush=" << defenceBonus.crush << ", Magic=" << defenceBonus.magic
        << ", Range=" << defenceBonus.range << '\n';
    std::cout << "Combat Bonus: "
        << "MeleeStrength=" << combatBonus.meleeStrength
        << ", RangedStrength=" << combatBonus.rangedStrength
        << ", MagicDamage=" << combatBonus.magicDamage << '\n';
}