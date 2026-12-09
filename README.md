# C++ dungeon explorer

A console game made for a C++ course project by Eric Monne and Neyl Bajon Bouzid.

Each game generates a 21×21 maze using recursive backtracking. The player starts with 100 health points and must reach the exit while collecting treasure and dealing with traps and monsters. A breadth-first search can display the shortest route to the exit.

## Contributions

I (Eric Monne) implemented the `Donjon` class, including recursive backtracking for maze generation and breadth-first search (BFS) for shortest-path finding. I also wrote the game loop in `Main.cpp` and made subsequent changes to the tile, factory and adventurer classes.

Neyl Bajon Bouzid contributed the initial `CaseFactory` and `Aventurier` implementations, along with tile type accessors (`getType`) and setters.

## Build and run

You need a C++17 compiler and Make. The game uses the standard library only.

```bash
make
./dungeon
```

Alternatively:

```bash
c++ -std=c++17 Main.cpp Aventurier.cpp Case.cpp CaseFactory.cpp Donjon.cpp -o dungeon
./dungeon
```

The build was checked on macOS with Apple Clang 21.

## Controls

Type a command and press Enter. The game prompts are in French.

| Key | Action |
| --- | --- |
| `z` / `s` | Move up / down |
| `q` / `d` | Move left / right |
| `p` | Show the shortest route to the exit |
| `b` / `f` | Fight / flee when meeting a monster |
| Ctrl+C | Stop the game |

On the map, `@` is the player, `#` a wall, `+` treasure, `M` a monster, `T` a trap, and `S` the exit. Dots mark empty passages along the suggested route.

## Code

- `Case` defines the tile hierarchy and display operators.
- `CaseFactory` creates tiles and assigns random treasure, damage and health values.
- `Donjon` handles maze generation, pathfinding and map display.
- `Aventurier` handles player state and encounters.
- `Main.cpp` runs the game loop.

The suggested route minimizes the number of moves; it does not account for damage from traps or monsters. There is no save/load feature.
