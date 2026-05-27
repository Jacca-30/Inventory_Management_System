#pragma once
#include <forward_list>
#include <string>

class Item;

class ItemLibrary {
private:
    std::forward_list<Item*> library;
    void loadJsonFile(const std::string& path);
public:
    ItemLibrary(const std::string& path);
    void printLibrary() const;
    ~ItemLibrary();
    Item* getItemById(int id) const;
};