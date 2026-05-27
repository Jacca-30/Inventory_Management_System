#pragma once
#include <list>
#include <string>
class Item;
class ItemLibrary;

class Inventory {
private:
	std::list<Item*> inventory;
	std::list<Item*>::iterator currItem;
	void loadJsonFile(const std::string& path);
	ItemLibrary& library;
public:
	Inventory(const std::string& path, ItemLibrary& lib);
	~Inventory();
	void outputInventory() const;
	void deleteCurrItem();
	void useCurrItem();
	void addItem(int id);
	static bool compareByName(const Item* a, const Item* b);
	void sortByName();
	static bool compareByType(const Item* a, const Item* b);
	void sortByType();
	void nextItem();
	void prevItem();
	void handleInput();
	void navigate();
	std::list<Item*>& getInventory();
	void setCurrItem(std::list<Item*>::iterator it);
	int size() const;
};