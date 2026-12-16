#include "Enemy.h"

Enemy::Enemy(const std::string& name, char symbol, int maxHp, int attack, int defense,
             int xpReward, bool isBoss, int x, int y)
    : Character(name, maxHp, attack, defense, x, y),
      symbol(symbol), xpReward(xpReward), boss(isBoss) {}
