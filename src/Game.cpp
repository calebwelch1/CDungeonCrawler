#include "Game.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>

namespace {
// The level layout. Letters/symbols are turned into objects by loadLevel():
//   @ player start   g goblin   O ogre (boss)
//   ! potion         / sword    ] shield
const std::vector<std::string> LEVEL_LAYOUT = {
    "##############################",
    "#@.....#........#............#",
    "#......#...g....#.....!......#",
    "#..!...#....../.#............#",
    "#......####.#####....g.......#",
    "#............................#",
    "#####.#######....#######.#####",
    "#.........#.......#..........#",
    "#..g......#...]...#.....O....#",
    "#.....!...#.......#..........#",
    "#............................#",
    "##############################",
};

const size_t MAX_MESSAGES = 5;

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}
}  // namespace

Game::Game() : player(0, 0), rng(std::random_device{}()) {
    loadLevel();
    addMessage("You enter the dungeon. Defeat the Ogre (O) to win!");
}

void Game::loadLevel() {
    map = LEVEL_LAYOUT;
    for (int y = 0; y < static_cast<int>(map.size()); y++) {
        for (int x = 0; x < static_cast<int>(map[y].size()); x++) {
            char c = map[y][x];
            switch (c) {
            case '@': player.x = x; player.y = y; break;
            //                       name      sym hp atk def xp  boss
            case 'g': enemies.emplace_back("Goblin", 'g', 8, 3, 0, 6, false, x, y); break;
            case 'O': enemies.emplace_back("Ogre",   'O', 30, 9, 2, 50, true, x, y); break;
            case '!': items.push_back({"Health Potion", ItemType::Potion, 10, '!', x, y}); break;
            case '/': items.push_back({"Iron Sword",    ItemType::Weapon, 3,  '/', x, y}); break;
            case ']': items.push_back({"Wooden Shield", ItemType::Armor,  2,  ']', x, y}); break;
            default: continue;  // walls and floor stay as they are
            }
            map[y][x] = '.';  // the object now lives in a vector, so the tile becomes floor
        }
    }
}

void Game::run() {
    while (running) {
        draw();
        std::cout << "> ";
        std::string line;
        if (!std::getline(std::cin, line)) break;  // end of input
        if (!line.empty()) {
            handleInput(static_cast<char>(std::tolower(static_cast<unsigned char>(line[0]))));
        }
    }
    draw();
    if (won) {
        std::cout << "\n*** VICTORY! You defeated the Ogre and cleared the dungeon! ***\n";
    } else if (!player.isAlive()) {
        std::cout << "\n*** GAME OVER. You were slain at level " << player.getLevel() << ". ***\n";
    } else {
        std::cout << "\nYou flee the dungeon. Goodbye!\n";
    }
}

void Game::draw() const {
    clearScreen();

    // Copy the map, then stamp items, enemies, and the player on top of it.
    std::vector<std::string> screen = map;
    for (const Item& item : items) screen[item.y][item.x] = item.symbol;
    for (const Enemy& e : enemies) {
        if (e.isAlive()) screen[e.y][e.x] = e.getSymbol();
    }
    screen[player.y][player.x] = '@';

    std::cout << "=== C++ DUNGEON CRAWLER ===\n\n";
    for (const std::string& row : screen) std::cout << row << '\n';

    int potions = static_cast<int>(player.getInventory().size());
    std::cout << "\nHP: " << player.getHp() << "/" << player.getMaxHp()
              << "   Level: " << player.getLevel()
              << "   XP: " << player.getXp() << "/" << player.getXpToNextLevel() << '\n'
              << "ATK: " << player.getAttack() << " (" << player.getWeaponName() << ")"
              << "   DEF: " << player.getDefense() << " (" << player.getArmorName() << ")"
              << "   Potions: " << potions << "\n\n";

    for (const std::string& msg : messages) std::cout << "  " << msg << '\n';
    std::cout << "\n[W/A/S/D] move  [P] drink potion  [Q] quit  (press Enter after each key)\n";
}

void Game::handleInput(char command) {
    switch (command) {
    case 'w': tryMove(0, -1); break;
    case 's': tryMove(0, 1); break;
    case 'a': tryMove(-1, 0); break;
    case 'd': tryMove(1, 0); break;
    case 'p': {
        int healed = player.usePotion();
        if (healed > 0) addMessage("You drink a potion and recover " + std::to_string(healed) + " HP.");
        else addMessage("You have no potions!");
        break;
    }
    case 'q': running = false; break;
    default: addMessage("Unknown command.");
    }
}

void Game::tryMove(int dx, int dy) {
    int nx = player.x + dx;
    int ny = player.y + dy;

    if (isWall(nx, ny)) {
        addMessage("You bump into a wall.");
        return;
    }

    // Walking into an enemy attacks it instead of moving ("bump to attack").
    if (Enemy* enemy = enemyAt(nx, ny)) {
        fight(*enemy);
        return;
    }

    player.x = nx;
    player.y = ny;

    // Pick up any item on the new tile.
    auto it = std::find_if(items.begin(), items.end(),
                           [&](const Item& i) { return i.x == nx && i.y == ny; });
    if (it != items.end()) {
        player.pickUp(*it);
        addMessage("You picked up: " + it->name + "!");
        items.erase(it);
    }
}

void Game::fight(Enemy& enemy) {
    // Player strikes first.
    int dmg = rollDamage(player.getAttack(), enemy.getDefense());
    enemy.takeDamage(dmg);
    addMessage("You hit the " + enemy.getName() + " for " + std::to_string(dmg) + " damage. (" +
               std::to_string(enemy.getHp()) + " HP left)");

    if (!enemy.isAlive()) {
        addMessage("The " + enemy.getName() + " dies! +" + std::to_string(enemy.getXpReward()) + " XP");
        if (player.gainXp(enemy.getXpReward())) {
            addMessage("LEVEL UP! You are now level " + std::to_string(player.getLevel()) +
                       ". Stats up and HP restored!");
        }
        if (enemy.isBoss()) {
            won = true;
            running = false;
        }
        return;
    }

    // Enemy survives and hits back.
    int enemyDmg = rollDamage(enemy.getAttack(), player.getDefense());
    player.takeDamage(enemyDmg);
    addMessage("The " + enemy.getName() + " hits you for " + std::to_string(enemyDmg) + " damage.");
    if (!player.isAlive()) running = false;
}

int Game::rollDamage(int attack, int defense) {
    // Attack minus defense, with a little randomness, never less than 1.
    std::uniform_int_distribution<int> variance(-1, 1);
    return std::max(1, attack - defense + variance(rng));
}

void Game::addMessage(const std::string& msg) {
    messages.push_back(msg);
    if (messages.size() > MAX_MESSAGES) messages.erase(messages.begin());
}

Enemy* Game::enemyAt(int x, int y) {
    for (Enemy& e : enemies) {
        if (e.isAlive() && e.x == x && e.y == y) return &e;
    }
    return nullptr;
}

bool Game::isWall(int x, int y) const {
    if (y < 0 || y >= static_cast<int>(map.size())) return true;
    if (x < 0 || x >= static_cast<int>(map[y].size())) return true;
    return map[y][x] == '#';
}
