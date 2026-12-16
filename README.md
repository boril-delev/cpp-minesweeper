# Minesweeper

A console version of the game Minesweeper.

## Features

- Menu, game and game over screens and navigation (with commands) between them.
- Creating a new game with difficulty presets or with custom properties.
- Restarting a game with the same mine placement (if the initial opened tile is the same).
- The first tile you open is never a mine (the mines are placed after the first move to prevent
  that).
- Opening a tile with no mines around it automatically opens its adjacent tiles.
- A remaining mine/flag counter.
- A `help` command which lists all available commands.

## Building

- Navigate to the project directory (in the terminal).
- Run the following command:
```
g++ -std=c++11 -Iinclude src/lib/vector.cpp src/lib/error.cpp src/game/field.cpp src/game/player-field.cpp src/game/game.cpp src/ui/line-stream.cpp src/ui/command.cpp src/ui/state.cpp src/main.cpp -o minesweeper
```

## Running

- Navigate to the project directory (in the terminal).
- Run `./minesweeper` (`.\minesweeper.exe` on Windows)
