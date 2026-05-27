#include "Item.h"
#include <iostream>

Item::Item(int id, const std::string& name, const std::string& type, int quantity, const std::string& description)
    : id(id), name(name), type(type), quantity(quantity), description(description) {}

void Item::print() const{
    std::cout << "Item: " << name << '\n'
        << "Type: " << type << '\n'
        << "Quantity: " << quantity << '\n'
        << "Description: " << description << '\n';
    std::cout << '\n';
}

void Item::printName() const {
    std::cout << name << '\n';
}

void Item::printNameId() const {
    std::cout << name << ", ID: " << id << '\n';
}

int Item::getId() const{
    return id;
}

std::string Item::getName() const {
    return name;
}

std::string Item::getType() const {
    return type;
}

Equipable::Equipable(int id, const std::string& name, const std::string& type, int quantity, const std::string& description, const std::string& equips, 
const CombatStats& atk, const CombatStats& def, const CombatBonus& cmb, const std::forward_list<SkillRequirement>& skillReqs)
    : Item(id, name, type, quantity, description), equipSlot(equips), 
    attackBonus(atk), defenceBonus(def), combatBonus(cmb), skillRequirements(skillReqs) {}

void Equipable::print() const {
    std::cout << "Item: " << name << '\n'
        << "Type: " << type << '\n'
        << "Quantity: " << quantity << '\n'
        << "Description: " << description << '\n'
        << "attackBonus: " << '\n' << "Stab " << attackBonus.stab << '\n' << "Slash " << attackBonus.slash << '\n' << "Crush " << attackBonus.crush
        << '\n' << "Magic " << attackBonus.magic << '\n' << "Range " << attackBonus.range << '\n'
        << "defenceBonus: " << '\n' << "Stab " << defenceBonus.stab << '\n' << "Slash " << defenceBonus.slash << '\n' << "Crush " << defenceBonus.crush
        << '\n' << "Magic " << defenceBonus.magic << '\n' << "Range " << defenceBonus.range << '\n'
        << "combatBonus: " << '\n' << "magicDamage " << combatBonus.magicDamage << '\n' << "meleeStrength " << combatBonus.meleeStrength << '\n'
        << "rangedStrength " << combatBonus.rangedStrength << '\n';
        if (!skillRequirements.empty()) {
            std::cout << "skillRequirements: " << '\n';
            for (const auto& req : skillRequirements) {
                std::cout << "Skill: " << req.skillName << '\n'
                    << "Level: " << req.requiredLevel << '\n';
            }
        }
    std::cout << '\n';
}

const std::string& Equipable::getEquipSlot() const {
    return equipSlot;
}

const CombatStats& Equipable::getAttackBonus(){
    return attackBonus;
}

const CombatStats& Equipable::getDefenceBonus(){
    return defenceBonus;
}

const CombatBonus& Equipable::getCombatBonus(){
    return combatBonus;
}

Equipable* Equipable::clone() const {
    return new Equipable(*this);
}

const std::forward_list<SkillRequirement>& Equipable::getSkillRequirements() const{
    return skillRequirements;
}

Usable::Usable(int id, const std::string& name, const std::string& type, int quantity,
const std::string& description, int ul)
    : Item(id, name, type, quantity, description), usesLeft(ul) {}

Usable* Usable::clone() const {
    return new Usable(*this);
}

Food::Food(int id, const std::string& name, const std::string& type, int quantity,
const std::string& description, int ul, int hp)
    : Usable(id, name, type, quantity, description, ul), hitPoints(hp) {
}

void Food::print() const {
    std::cout << "Item: " << name << '\n'
        << "Type: " << type << '\n'
        << "Quantity: " << quantity << '\n'
        << "Description: " << description << '\n'
        << "usesLeft: " << usesLeft << '\n'
        << "hitPoints: " << hitPoints << '\n';
    std::cout << '\n';
}

Food* Food::clone() const {
    return new Food(*this);
}

int SkillBoost::calculateBoost(int skillLevel) const {
    return (skillLevel * multiplier) + summand;
}

Potion::Potion(int id, const std::string& name, const std::string& type, int quantity,
const std::string& description, int usesl, const SkillBoost& bst)
    : Usable(id, name, type, quantity, description, usesl), boost(bst) {
}

void Potion::print() const {
    std::cout << "Item: " << name << '\n'
        << "Type: " << type << '\n'
        << "Quantity: " << quantity << '\n'
        << "Description: " << description << '\n'
        << "usesLeft: " << usesLeft << '\n'
        << "Boost: " << '\n' << "Skill " << boost.skill << '\n' << "Multiplier " << boost.multiplier << '\n'
        << "Summand " << boost.summand << '\n';
    std::cout << '\n';
}

Potion* Potion::clone() const {
    return new Potion(*this);
}