# Holy Diver _Hansung Jang (08.11.2026.)

Holy Diver is a Windows console game written in C++17.

## Build and run

Install GNU Make and Visual Studio Build Tools with the MSVC C++ compiler. In PowerShell, open the `project` directory containing the `Makefile` and map files, then run:

```powershell
make
.\holydiver.exe
```

The Makefile compiles the six C++ source files into `.obj` files and links them into `holydiver.exe`. Run `make play` to build and launch the game in one step.

At the map prompt, press Enter to load `Map/Map0.txt`, or enter the path to another map file.

If Visual Studio Build Tools is installed in a different location from the Makefile default, pass the actual `Common7\Tools` directory to Make:

```powershell
make "VSDEV_TOOLS=C:\path\to\BuildTools\Common7\Tools"
```

![alt text](image.png)

## Source structure

| Header | Responsibility |
| --- | --- |
| `Enemy.hpp` | Declares the base `Enemy` class and the moving and stationary enemy types. |
| `Player.hpp` | Declares `Player`, which tracks health, oxygen, position, available lights, and survival status. |
| `World.hpp` | Declares `World`, which loads and renders the map and handles movement, enemy collisions, and lighting. |
| `GameManager.hpp` | Declares `ControlManager`, which handles input, runs the game loop, and manages restart and exit. |

The entry point in `holydiver.cpp` creates a `ControlManager` and calls its `run()` method.

## AI use disclosure

AI was used during development to:

- Help write the Makefile rules for compiling the source files and linking the executable.
- Learn how to separate class declarations into `.hpp` files and member function definitions into `.cpp` files.
- Review the code and check for missing functionality.
- Consult examples for using `std::unique_ptr<Enemy>` in `enemyContainer` and using type casts to handle movable enemies in `World.cpp`.

## Controls and level rules

Enter one command per line: WASD moves, IJKL illuminates an adjacent direction,
U opens inventory, R asks to restart, E surfaces, and Q quits.
A blocked movement still uses oxygen. Lighting uses one battery charge and
reveals the 3-by-3 area centered on the adjacent tile. Revealed moving enemies
activate immediately. An enemy deals damage once and is removed on collision.

Collect F, then press E to finish a level. Before collecting F, E restores the
current level. Restart and early surfacing restore health, oxygen, battery,
enemies and objectives, and clear inventory. Advancing restores player resources
and preserves collected inventory. Map0, Map1 and Map2 are the three stages;
subsequent maps are resolved beside the selected map. Map2 completes the game.

Maps must be square (at most 1000 by 1000), have exactly one P/p, and use only
P/p, O/o (water), X/x (wall), M (moving enemy), m (fixed enemy), L/l (battery),
A/a (oxygen), and optionally one reachable F. Without F, a reachable objective
is generated. Random items are limited to available empty tiles.
Invalid maps are rejected before replacing the current level. EOF exits cleanly.

## Regression test

From a Visual Studio developer shell in the project directory:

```powershell
cl /nologo /W4 /WX /EHsc /std:c++17 tests/regression.cpp Enemy.cpp Player.cpp World.cpp Item.cpp /Fe:regression.exe
.\regression.exe
```

The regression executable creates `testmap.txt` in its working directory.
Run it in a temporary directory if that filename is already in use.
