#pragma once
#include "Character.h"
#include "Item.h"
#include <optional>
#include <vector>

// The hero. Adds leveling, experience, and an inventory on top of Character.
class Player : public Character {
public:
    Player(int x, int y);

    int getLevel() const { return level; }
    int getXp() const { return xp; }
    int getXpToNextLevel() const { return level * 10; }

    // Base stats plus whatever the equipped weapon/armor give.
    int getAttack() const override;
    int getDefense() const override;

    // Adds XP and returns true if the player leveled up.
    bool gainXp(int amount);

    // Picks up an item: weapons/armor are equipped, potions go in the bag.
    void pickUp(const Item& item);

    // Drinks the first potion in the bag. Returns the amount healed (0 if no potion).
    int usePotion();

    const std::vector<Item>& getInventory() const { return inventory; }
    std::string getWeaponName() const;
    std::string getArmorName() const;

private:
    void levelUp();

    int level = 1;
    int xp = 0;
    std::vector<Item> inventory;     // potions
    std::optional<Item> weapon;      // empty until a weapon is found
    std::optional<Item> armor;
};
