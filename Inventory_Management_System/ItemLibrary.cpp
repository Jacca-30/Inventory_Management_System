#include "ItemLibrary.h"
#include "Item.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>

using json = nlohmann::json;

ItemLibrary::ItemLibrary(const std::string& path) {
    loadJsonFile(path);
}

ItemLibrary::~ItemLibrary() {
    for (Item* item : library) {
        delete item;
    }
}

void ItemLibrary::loadJsonFile(const std::string& path) {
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
            library.push_front(eq);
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
            library.push_front(food);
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
            library.push_front(potion);
            //potion->print();
        }

        else {
            std::cout << "Unknown item type: " << type << "\n";
        }
    }
}

void ItemLibrary::printLibrary() const {
    for (auto& i : library) {
        i->printNameId();
    }
}

Item* ItemLibrary::getItemById(int id) const{
    for (Item* item : library) {
        if (item->getId() == id) return item;
    }
    return nullptr;
}