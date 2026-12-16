#pragma once
#include <string>

// The three kinds of items the player can find.
enum class ItemType {
    Potion,  // restores HP when used
    Weapon,  // adds to attack when equipped
    Armor    // adds to defense when equipped
};

// A simple data struct: an item lying on the map or sitting in the inventory.
struct Item {
    std::string name;
    ItemType type;
    int value;    // heal amount, attack bonus, or defense bonus depending on type
    char symbol;  // how it is drawn on the map
    int x = 0;
    int y = 0;
};
