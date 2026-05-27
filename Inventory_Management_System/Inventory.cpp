#include "Inventory.h"
#include "Item.h"
#include "ItemLibrary.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <list>
#include <chrono>
#include <thread>
#include <conio.h>

using json = nlohmann::json;

Inventory::Inventory(const std::string& path, ItemLibrary& lib): library(lib) {
    loadJsonFile(path);
}

Inventory::~Inventory() {
    for (Item* item : inventory) {
        delete item;
    }
}

void Inventory::loadJsonFile(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    json itemsJson;
    file >> itemsJson;

    for (const auto& itemJson : itemsJson) {
        std::string type = itemJson.value("type", "");
        if (type == "Weapon" || type == "Armor" || type == "Accessory" || type == "Ammunition") {
            CombatStats atk{
                itemJson["attackBonus"].value("stab", 0),
                itemJson["attackBonus"].value("slash", 0),
                itemJson["attackBonus"].value("crush", 0),
                itemJson["attackBonus"].value("magic", 0),
                itemJson["attackBonus"].value("range", 0)
            };
            CombatStats def{
                itemJson["defenceBonus"].value("stab", 0),
                itemJson["defenceBonus"].value("slash", 0),
                itemJson["defenceBonus"].value("crush", 0),
                itemJson["defenceBonus"].value("magic", 0),
                itemJson["defenceBonus"].value("range", 0)
            };
            CombatBonus cmb{
                itemJson["combatBonus"].value("meleeStrength", 0),
                itemJson["combatBonus"].value("rangedStrength", 0),
                itemJson["combatBonus"].value("magicDamage", 0)
            };
            std::forward_list<SkillRequirement> reqs;
            if (itemJson.contains("skillRequirements")) {
                for (const auto& req : itemJson["skillRequirements"]) {
                    reqs.push_front({ req.value("skillName", ""), req.value("requiredLevel", 0) });
                }
            }
            Equipable* eq = new Equipable(
                itemJson.value("id", 0),
                itemJson.value("name", ""),
                type,
                itemJson.value("quantity", 1),
                itemJson.value("description", ""),
                itemJson.value("equipSlot", ""),
                atk, def, cmb, reqs
            );
            inventory.push_front(eq);
            //eq->print();

        }

        else if (type == "Food") {
            Food* food = new Food(
                itemJson.value("id", 0),
                itemJson.value("name", ""),
                type,
                itemJson.value("quantity", 1),
                itemJson.value("description", ""),
                itemJson.value("usesLeft", 1),
                itemJson.value("hitPoints", 0)
            );
            inventory.push_front(food);
            //food->print();
        }

        else if (type == "Potion") {
            SkillBoost bst{
                itemJson["boost"].value("skill", ""),
                itemJson["boost"].value("multiplier", 0.0),
                itemJson["boost"].value("summand", 0)
            };
            Potion* potion = new Potion(
                itemJson.value("id", 0),
                itemJson.value("name", ""),
                type,
                itemJson.value("quantity", 1),
                itemJson.value("description", ""),
                itemJson.value("usesLeft", 1),
                bst
            );
            inventory.push_front(potion);
            //potion->print();
        }

        else {
            std::cout << "Unknown item type: " << type << "\n";
        }
    }
    currItem = inventory.begin();
}

void Inventory::outputInventory() const {
    if(!inventory.empty())
    for (auto& item : inventory) {
        if (item == *currItem) {
            std::cout << '>';
            item->printName();
        }
        else {
            item->printName();
        }
    }
    else {
        std::cout << "Inventory is empty." << '\n';
    }
}

void Inventory::deleteCurrItem() {
    if (inventory.empty() || currItem == inventory.end())
        return;
    std::list<Item*>::iterator nextIt = inventory.erase(currItem);
    if (!inventory.empty() && nextIt == inventory.end()) {
        currItem = inventory.begin();
    }
    else {
        currItem = nextIt;
    }
}

void Inventory::useCurrItem() {
    Item* item = *currItem;
    Potion* potion = dynamic_cast<Potion*>(item);
    Food* food = dynamic_cast<Food*>(item);
    if (potion) {
        //potion->use();
    }
    else if (food) {
        //food->use();
    }
    else {
        std::cout << "Not a usable item." << '\n';
        std::this_thread::sleep_for(std::chrono::seconds(1));
        return;
    }
}

void Inventory::addItem(int id) {
    if (id != -1) { // Character's unequip() method uses this branch.
        const Item* libItem = library.getItemById(id);
        Item* newItem = libItem->clone();
        inventory.push_back(newItem);
    }
    else {
        std::cout << "Type ID number for an item from library to be added into inventory:" << '\n';
        int id;
        library.printLibrary();
        std::cin >> id;
        const Item* libItem = library.getItemById(id);
        if (!libItem) {
            std::cout << "No such item with this ID: " << id << " in library." << '\n';
            return;
        }
        Item* newItem = libItem->clone();
        inventory.push_back(newItem);
        std::cout << "Added item to inventory: ";
        newItem->printName();
        std::cout << '\n';
    }
}

bool Inventory::compareByName(const Item* a, const Item* b) {
    return a->getName() < b->getName();
}

void Inventory::sortByName() {
    inventory.sort(compareByName);
    outputInventory();
}

bool Inventory::compareByType(const Item* a, const Item* b) {
    return a->getType() < b->getType();
}

void Inventory::sortByType() {
    inventory.sort(compareByType);
    outputInventory();
}

void Inventory::nextItem(){
    if (inventory.empty() || currItem == inventory.end())
        return;
    auto nextIt = std::next(currItem);
    if (nextIt != inventory.end()) {
        currItem = nextIt;
    }
    else {
        currItem = inventory.begin();
    }
}

void Inventory::prevItem() {
    if (inventory.empty())
        return;
    if (currItem == inventory.begin()) {
        currItem = std::prev(inventory.end());
    }
    else {
        currItem = std::prev(currItem);
    }
}

void Inventory::handleInput(){
    char input;
    while (true) {
        input = _getch();
        if (input == 'w' || input == 'W') {
            prevItem();
            outputInventory();
        }
        else if (input == 's' || input == 'S') {
            nextItem();
            outputInventory();
        }
        else if (input == 'q' || input == 'Q') {
            std::cout << "Exiting navigation.\n";
            break;
        }
    }
}

void Inventory::navigate(){
    std::cout << "[W] - Up, [S] - Down, [D] - Delete selected item, [A] - Add item from library, [U] - Use item, [Q] - Quit Inventory\n"
    << "[N] - Sort by name, [T] - Sort by type, [C] - Check item info" << '\n';
    outputInventory();
    char input;
    while (true) {
        input = _getch();
        switch (input) {
        case 'w':
        case 'W':
            prevItem();
            break;
        case 's':
        case 'S':
            nextItem();
            break;
        case 'd':
        case 'D':
            deleteCurrItem();
            break;
        case 'a':
        case 'A':
            addItem(-1);
            break;
            break;
        case 'u':
        case 'U':
            useCurrItem();
            break;
        case 'n':
        case 'N':
            sortByName();
            break;
        case 't':
        case 'T':
            sortByType();
            break;
        case 'c':
        case 'C':
            system("cls");
            (*currItem)->print();
            std::this_thread::sleep_for(std::chrono::seconds(2));
            break;
        case 'q':
        case 'Q':
            std::cout << "Quit Inventory.\n";
            return;
        }
        system("cls");
        std::cout << "[W] - Up, [S] - Down, [D] - Delete selected item, [A] - Add item from library, [U] - Use item, [Q] - Quit Inventory, [N] - Sort by name, [T] - Sort by type, [C] - Check item info" << '\n';
        outputInventory();
    }
}

std::list<Item*>& Inventory::getInventory(){
    return inventory;
}

void Inventory::setCurrItem(std::list<Item*>::iterator it) {
    currItem = it;
}

int Inventory::size() const{
    return inventory.size();
}
