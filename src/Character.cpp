#include "Character.h"
#include <algorithm>

Character::Character(const std::string& name, int maxHp, int attack, int defense, int x, int y)
    : x(x), y(y), name(name), hp(maxHp), maxHp(maxHp), attack(attack), defense(defense) {}

void Character::takeDamage(int amount) {
    hp = std::max(0, hp - amount);
}

void Character::heal(int amount) {
    hp = std::min(maxHp, hp + amount);
}
