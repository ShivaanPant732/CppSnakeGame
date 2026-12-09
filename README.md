# C++ Snake Game
(The git is kinda messy I think because I deleted the repo at first thinking I wasn't gonna finish the project)

A classic Snake game written in C++ using [raylib](https://www.raylib.com/). My first C++ Project

How to play

| Key | Action |
| --- | --- |
| Arrow keys | Move the snake |
| R | Restart the game |
| Esc | Quit |

Eat the red apples to grow and raise your score. The game ends if the snake runs into a wall or its own body.

Building (macOS)

1. Install raylib with [Homebrew]:
   ```bash
   brew install raylib
   ```
2. Build the game:
   ```bash
   ./build.bash
   ```
3. Run it:
   ```bash
   ./main
   ```

In VS Code you can also press **Cmd+Shift+B** to build and run.

Project files

- `snake.cpp`: the game source code
- `build.bash`: build script
