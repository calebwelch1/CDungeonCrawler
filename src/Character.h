#pragma once
#include <string>

// Base class for anything that can fight: the Player and every Enemy.
class Character {
public:
    Character(const std::string& name, int maxHp, int attack, int defense, int x, int y);
    virtual ~Character() = default;

    const std::string& getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    bool isAlive() const { return hp > 0; }

    // Virtual so the Player can add bonuses from equipped items.
    virtual int getAttack() const { return attack; }
    virtual int getDefense() const { return defense; }

    void takeDamage(int amount);
    void heal(int amount);

    int x;
    int y;

protected:
    std::string name;
    int hp;
    int maxHp;
    int attack;
    int defense;
};
