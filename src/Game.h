#pragma once
#include "Enemy.h"
#include "Item.h"
#include "Player.h"
#include <random>
#include <string>
#include <vector>

// Owns the map, the player, the enemies, and the items, and runs the main loop.
class Game {
public:
    Game();
    void run();

private:
    void loadLevel();
    void draw() const;
    void handleInput(char command);
    void tryMove(int dx, int dy);
    void fight(Enemy& enemy);
    int rollDamage(int attack, int defense);
    void addMessage(const std::string& msg);

    Enemy* enemyAt(int x, int y);
    bool isWall(int x, int y) const;

    std::vector<std::string> map;  // walls '#' and floor '.' only
    Player player;
    std::vector<Enemy> enemies;
    std::vector<Item> items;       // items still lying on the floor
    std::vector<std::string> messages;
    std::mt19937 rng;
    bool running = true;
    bool won = false;
};
