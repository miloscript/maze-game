# Maze Game

A fullscreen maze game built with Raylib in C where you navigate through a maze to find the golden treasure. Features both single-player and **2-player multiplayer** over local network!

## Features

- 🎲 **Randomly generated maze** - Every game is unique!
- **Fullscreen maze navigation** that scales to your screen
- **Wall collision detection** with smooth sliding mechanics
- **Animated golden pickup** in the center of the maze (goal)
- **Win condition** when you collect the treasure
- **Modular code structure** with separate files for different game systems
- **60 FPS** smooth gameplay

## Controls

- **Arrow Keys** or **WASD**: Navigate through the maze
- **R**: Restart with a new randomly generated maze
- **ESC**: Exit the game

## Objective

Navigate through the maze and find the golden treasure in the center. When you collect it, you win! Press **R** anytime to generate a new maze and start over.

## Requirements

- Raylib library
- GCC compiler
- macOS (with OpenGL frameworks)

## Building and Running

### Quick Start

```bash
make run
```

### Build Only

```bash
make
```

### Run After Building

```bash
./game
```

### Clean Build Files

```bash
make clean
```

## Code Structure

The game is organized into modular components with a clean directory structure:

```
game/
├── main.c              # Main game loop and state management
├── include/            # Header files
│   ├── player.h       # Player interface
│   ├── maze.h         # Maze interface
│   ├── collision.h    # Collision detection interface
│   └── pickup.h       # Pickup interface
├── src/               # Implementation files
│   ├── player.c       # Player logic and rendering
│   ├── maze.c         # Maze system and rendering
│   ├── collision.c    # Collision detection algorithms
│   ├── pickup.c       # Pickup animation and logic
│   └── network.c      # Multiplayer networking (TCP sockets)
├── obj/               # Object files (generated)
├── Makefile           # Build configuration
└── README.md          # Documentation
```

### Module Descriptions:

- **`main.c`** - Game initialization, main loop, and win condition
- **`player.h/c`** - Player structure, movement, and rendering
- **`maze.h/c`** - Maze layout, grid system, and rendering
- **`collision.h/c`** - Circle-rectangle and circle-circle collision detection
- **`pickup.h/c`** - Animated goal pickup with sparkle effects

## How It Works

1. **Initialization**: Creates a fullscreen window and initializes all game components
2. **Maze Generation**: Uses recursive backtracking (DFS) algorithm to generate a unique maze each game
   - Starts with a grid of walls
   - Carves paths randomly using depth-first search
   - Ensures borders remain as walls
   - Guarantees start position (top-left) and goal (center) are accessible
   - Adds extra openings for better gameplay
3. **Maze System**: 15x20 grid-based maze that scales to screen size
4. **Player Movement**: Smooth movement with delta time (250 pixels/second)
5. **Collision Detection**:
   - Circle-to-rectangle collision for walls
   - Circle-to-circle collision for pickup
   - Smart sliding along walls when hitting corners
6. **Pickup Animation**: Pulsing golden treasure with sparkle effects
7. **Win Condition**: Detecting when player touches the pickup
8. **Rendering**: 60 FPS with layered drawing (maze → pickup → player → UI)

## Next Steps to Expand

- Add enemies that patrol the maze
- Implement a timer or scoring system
- Create multiple levels with different maze layouts
- Add sound effects and music
- Add power-ups or special abilities
- Create a minimap to help navigation
- Add multiple pickups or collectibles
