<p align="center">
  <img src="Graphics/gameplay.png" alt="Snake Gameplay" width="600">
</p>

# 🐍 Retro Snake Game (C++ + Raylib)

A classic Snake game with modern features including high scores system, player names, and retro graphics.

**By:** @Menmen770

---

## 📁 Project Structure

```
snake-Raylib-CPP-Templat/
├── main.cpp              # Main game loop and state management
├── src/                  # Source files
│   ├── game.cpp          # Game logic and rendering
│   ├── snake.cpp         # Snake entity (movement, collision)
│   ├── food.cpp          # Food spawning and texture
│   ├── highscore.cpp     # High scores system with persistence
│   └── utils.cpp         # Helper functions (timing, collision)
├── include/              # Header files
│   ├── game.h
│   ├── snake.h
│   ├── food.h
│   ├── highscore.h
│   ├── utils.h
│   ├── colors.h          # Color definitions
│   └── constants.h       # Game constants (grid size, etc.)
├── Graphics/             # Game textures and images
│   ├── logo.png          # Game logo
│   ├── logo.ico          # Windows icon
│   ├── gameplay.png      # Screenshot for README
│   └── food.png          # Food texture
├── Sounds/               # Sound effects (eat.mp3, gameOver.mp3)
├── backup/               # Backup of original monolithic code
├── .vscode/              # VS Code configuration
├── Makefile              # Build configuration
├── GAME_README.txt       # End-user documentation
└── RetroSnake-Game.zip   # Distribution package for players
```

---

## 🚀 For Developers

### Prerequisites

- **MinGW-w64** (GCC compiler for Windows)
- **Raylib 4.5+** installed at `C:/raylib/raylib`
- **VS Code** with C/C++ extension (recommended)

### Build and Run

1. **Clone the Repository:**

   ```bash
   git clone https://github.com/Menmen770/Retro-Snake-Raylib-Game.git
   cd Retro-Snake-Raylib-Game
   ```

2. **Build (Debug Mode):**

   ```bash
   mingw32-make RAYLIB_PATH=C:/raylib/raylib PROJECT_NAME=main OBJS=*.cpp BUILD_MODE=DEBUG
   ```

3. **Build (Release Mode):**

   ```bash
   mingw32-make RAYLIB_PATH=C:/raylib/raylib PROJECT_NAME=main OBJS=*.cpp
   ```

4. **Run:**
   ```bash
   ./main.exe
   ```

### VS Code Tasks

Press `Ctrl+Shift+B` to see build tasks:

- **build debug** - Debug build with symbols
- **build release** - Optimized release build

Press `F5` to build and debug.

---

## 🎮 For Players

**Just want to play?** Extract `RetroSnake-Game.zip` and run `RetroSnake.exe` - no installation needed!

### Controls

| Action           | Key                 |
| :--------------- | :------------------ |
| Move Snake       | Arrow Keys          |
| View High Scores | CTRL + H (in game)  |
| View High Scores | H (from game over)  |
| Restart Game     | SPACE (after death) |
| Back from Scores | ESC                 |

### Features

- 🏆 **Top 10 High Scores** with player names
- 🎨 **Retro pixel art** graphics
- 🔊 **Sound effects** for eating food
- 🎯 **Edge wrapping** - snake appears on opposite side
- 📝 **Name entry** for new high scores

---

## 🤝 Credits

- Developed by [Menmen770](https://github.com/Menmen770)
- Built with [Raylib](https://www.raylib.com/) by Ramon Santamaria
- Inspired by classic Nokia Snake

---

## 📄 License

This project is open source and available under the MIT License.
