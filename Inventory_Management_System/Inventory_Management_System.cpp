#include <iostream>
#include <string>
#include <conio.h>
#include "ItemLibrary.h"
#include "Inventory.h"
#include "Character.h"

int main() {
    ItemLibrary lib("json/items.json");
    Inventory* inv = new Inventory("json/inventory_spare.json", lib);
    //Inventory* inv = new Inventory("json/inventory.json", lib);
    Character ch("json/character.json", lib, inv);
    //Character ch("json/character_spare.json", lib, inv);
    char input;
    std::cout << "[I] - Access Inventory, [C] - Access Character, [Q] - Quit" << '\n';
    while (true) {
        input = _getch();
        switch (input) {
        case 'c':
        case 'C':
            ch.navigate();
            break;
        case 'I':
        case 'i':
            inv->navigate();
            break;
        case 'Q':
        case 'q':
            return 0;
        }
        system("cls");
        std::cout << "[I] - Access Inventory, [C] - Access Character, [Q] - Quit" << '\n';
        //std::cout << inv->size();
    }

    return 0;
}