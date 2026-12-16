#pragma once
#include "Character.h"

// An enemy is a Character that also knows how to draw itself
// and how much experience it is worth when defeated.
class Enemy : public Character {
public:
    Enemy(const std::string& name, char symbol, int maxHp, int attack, int defense,
          int xpReward, bool isBoss, int x, int y);

    char getSymbol() const { return symbol; }
    int getXpReward() const { return xpReward; }
    bool isBoss() const { return boss; }

private:
    char symbol;
    int xpReward;
    bool boss;
};
