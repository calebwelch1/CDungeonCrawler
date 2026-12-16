#include "Player.h"

Player::Player(int x, int y)
    : Character("Hero", 20, 4, 1, x, y) {}

int Player::getAttack() const {
    return attack + (weapon ? weapon->value : 0);
}

int Player::getDefense() const {
    return defense + (armor ? armor->value : 0);
}

bool Player::gainXp(int amount) {
    xp += amount;
    bool leveled = false;
    // A loop handles the case where one kill is worth several levels.
    while (xp >= getXpToNextLevel()) {
        xp -= getXpToNextLevel();
        levelUp();
        leveled = true;
    }
    return leveled;
}

void Player::levelUp() {
    level++;
    maxHp += 5;
    attack += 2;
    defense += 1;
    hp = maxHp;  // full heal as a reward
}

void Player::pickUp(const Item& item) {
    switch (item.type) {
    case ItemType::Potion:
        inventory.push_back(item);
        break;
    case ItemType::Weapon:
        // Only equip if it is better than what we already have.
        if (!weapon || item.value > weapon->value) {
            weapon = item;
        }
        break;
    case ItemType::Armor:
        if (!armor || item.value > armor->value) {
            armor = item;
        }
        break;
    }
}

int Player::usePotion() {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if (it->type == ItemType::Potion) {
            int before = hp;
            heal(it->value);
            inventory.erase(it);
            return hp - before;
        }
    }
    return 0;
}

std::string Player::getWeaponName() const {
    return weapon ? weapon->name : "Fists";
}

std::string Player::getArmorName() const {
    return armor ? armor->name : "Clothes";
}
