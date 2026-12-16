# C++ Dungeon Crawler

A small turn-based dungeon crawler that runs in the console. You explore one level, collect items, fight goblins to gain experience and levels, then defeat the Ogre boss to win.

```
##############################
#@.....#........#............#
#......#...g....#.....!......#
#..!...#....../.#............#
#......####.#####....g.......#
#............................#
#####.#######....#######.#####
#.........#.......#..........#
#..g......#...]...#.....O....#
#.....!...#.......#..........#
#............................#
##############################

HP: 20/20   Level: 1   XP: 0/10
ATK: 4 (Fists)   DEF: 1 (Clothes)   Potions: 0
```

## How to build and run

You need Visual Studio with the **Desktop development with C++** workload.

```
build.bat
build\dungeon.exe
```

(You can also add the files in `src/` to a Visual Studio console project, or build with any C++17 compiler, for example `g++ -std=c++17 src/*.cpp -o dungeon`.)

## How to play

| Key | Action |
|-----|--------|
| W A S D | Move up / left / down / right |
| P | Drink a health potion |
| Q | Quit |

Press **Enter** after each key. To attack an enemy, walk into it.

| Symbol | Meaning |
|--------|---------|
| `@` | You |
| `g` | Goblin: 8 HP, worth 6 XP |
| `O` | Ogre (boss): 30 HP, worth 50 XP. Defeat it to win. |
| `!` | Health Potion: restores 10 HP |
| `/` | Iron Sword: +3 attack |
| `]` | Wooden Shield: +2 defense |
| `#` | Wall |

## Game rules

- **Combat:** damage = attacker's ATK − defender's DEF, ±1 at random, and always at least 1. You strike first. If the enemy survives, it hits back.
- **Experience:** killing an enemy gives XP. Reaching the next level needs `level × 10` XP.
- **Leveling up:** +5 max HP, +2 ATK, +1 DEF, and full HP.
- **Items:** you pick an item up by walking onto it. A weapon or armor is equipped automatically if it's better than what you have. Potions go into your bag.

## Project structure

```
src/
  main.cpp        Program entry point: creates a Game and runs it
  Game.h/.cpp     Main loop, map, drawing, input, movement, combat
  Character.h/.cpp  Base class for anything that fights (HP, attack, defense)
  Player.h/.cpp   The hero: XP, leveling, inventory, equipment
  Enemy.h/.cpp    Enemies: map symbol, XP reward, boss flag
  Item.h          Item data (potion / weapon / armor)
build.bat         Finds Visual Studio and compiles everything into build\dungeon.exe
```

### What each file does

- **`main.cpp`**: kept minimal on purpose. It creates a `Game` object and calls `run()`.
- **`Game`**: the core of the program.
  - `loadLevel()` reads the hard-coded text map. Each special character (`g`, `O`, `!`, ...) becomes an `Enemy` or `Item` object stored in a `std::vector`, and its tile becomes plain floor.
  - `run()` is the game loop: draw the screen, read a command, update the game, repeat until you win, die, or quit.
  - `draw()` copies the map and stamps the items, enemies, and player on top. Then it prints the status bar and the last 5 messages.
  - `tryMove()` handles walls, "bump to attack", and item pickup.
  - `fight()` runs one round of combat and handles XP, level ups, death, and the win condition.
  - `rollDamage()` uses `std::mt19937` from `<random>` for the damage variance.
- **`Character`**: the base class. It holds the stats every fighter shares. `getAttack()` and `getDefense()` are `virtual` so subclasses can change them.
- **`Player`**: inherits from `Character`. It overrides `getAttack()`/`getDefense()` to add equipment bonuses, and adds XP, leveling, and a potion inventory (`std::vector<Item>`). Equipment slots are `std::optional<Item>` because they're empty until you find something.
- **`Enemy`**: inherits from `Character`. It adds the map symbol, XP reward, and an `isBoss` flag.
- **`Item`**: a plain `struct` with an `enum class ItemType`.

### C++ concepts used

- Classes, constructors with initializer lists, encapsulation (`private`/`protected`)
- Inheritance and polymorphism (`virtual` / `override`)
- `enum class`, `struct`
- STL containers and algorithms: `std::vector`, `std::string`, `std::optional`, `std::find_if` with a lambda
- `<random>` for random numbers
- Header/source file separation with `#pragma once`
- An anonymous namespace for file-local constants and helpers

## How this was made (AI-assisted development)

The project was built in a session with an AI coding agent (Claude Code), as the assignment asked. I described what I wanted: a simple one-level dungeon crawler with an enemy, an experience system, and items, kept small. The agent then:

1. Proposed a design: a `Character` base class with `Player` and `Enemy` subclasses, an `Item` struct, and a `Game` class that owns everything.
2. Wrote the source files and a build script for the Visual Studio compiler already on my machine.
3. Compiled with warnings turned up (`/W4`) and got a clean build.
4. Caught a design issue in its own first draft and fixed it. The equipment slots were raw pointers into the object's own members, which would dangle if a `Player` were ever copied. It replaced them with `std::optional`.
5. Tested the game by writing a small bot script. The bot played the game automatically and confirmed that every area can be reached and the game can be won.
6. Tuned the balance from the test results. The Ogre was too easy at first (the bot never needed a potion), so its attack was raised from 7 to 9.

My role was to set the requirements and scope, review the code and design, and check the result. That matches how a lot of software work is done now: the engineer directs and reviews, and the AI does much of the typing.
