# Pong Game

A classic Pong game implementation in C++ using SDL2, featuring both single-player (VS AI) and local multiplayer (VS Player) modes.

## Quick Start

```bash
# Install dependencies (macOS)
brew install sdl2 sdl2_ttf

# Build
mkdir build && cd build
cmake ..
make

# Run
./pong
```

Choose **VS AI** to play against the computer, or **VS Player** for local multiplayer!

## Screenshots

### Main Menu
![Main Menu](screenshots/menu.png)

Choose between VS AI mode, VS Player mode, or quit the game.

### Gameplay
![Gameplay](screenshots/game-play.png)

Dynamic gameplay with real-time scoring, smooth paddle movement, and realistic ball physics.

## Features

- **Two Game Modes**: Play against a realistic AI or challenge a friend in local multiplayer
- **Full Game States**: Complete menu system, pause functionality, and game over screens
- **Enhanced Gameplay**: Ball speed increases on paddle hits, serve system with delay, dynamic ball spin based on paddle hit position
- **Realistic AI Opponent**: AI with reaction time delays, prediction errors, and speed limits for human-like gameplay
- **TrueType Font Rendering**: Clean text display using SDL2_ttf for menus and scores
- **Modern C++ Design**: Object-oriented architecture with proper memory management using smart pointers and RAII
- **Game Mechanics**:
  - First to 5 points wins
  - Ball bounces off paddles and walls
  - Speed increases with each paddle hit (capped at 2x)
  - 0.5 second serve delay after each point

## Requirements

- **C++ Compiler**: C++17 or higher
- **CMake**: Version 3.11.3 or higher
- **SDL2**: Simple DirectMedia Layer 2
- **SDL2_ttf**: TrueType font rendering library

## Installation

### macOS

Install SDL2 and SDL2_ttf using Homebrew:
```bash
brew install sdl2 sdl2_ttf
```

### Ubuntu/Debian

Install SDL2 and SDL2_ttf using apt:
```bash
sudo apt-get update
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

### Windows

Download SDL2 and SDL2_ttf development libraries from [libsdl.org](https://www.libsdl.org/download-2.0.php) and follow the installation instructions.

## Building

1. Create a build directory:
```bash
mkdir build
cd build
```

2. Generate build files with CMake:
```bash
cmake ..
```

3. Compile the project:
```bash
make
```

4. Run the game:
```bash
./pong
```

## Controls

### Menu Navigation
- **W/S** or **Arrow Keys**: Navigate menu options
- **Enter**: Select menu option

### Gameplay - VS AI Mode
- **W**: Move Player 1 paddle up
- **S**: Move Player 1 paddle down
- **ESC**: Pause game

### Gameplay - VS Player Mode
- **Player 1 (Left Paddle)**:
  - **W**: Move up
  - **S**: Move down
- **Player 2 (Right Paddle)**:
  - **Up Arrow**: Move up
  - **Down Arrow**: Move down
- **ESC**: Pause game

### General
- **Close Window**: Quit game

## Game Modes

### VS AI
Play against a computer-controlled opponent with realistic behavior. The AI features reaction delays, prediction errors, and speed limitations to provide a challenging but beatable opponent.

### VS Player
Challenge a friend on the same keyboard. Player 1 uses W/S keys, Player 2 uses arrow keys. Perfect for local multiplayer fun!

## Game Rules

- The game is played to 5 points
- When a player reaches 5 points, the game over screen displays the winner
- Ball bounces off the top and bottom walls
- Ball bounces off paddles with increased speed and spin
- Ball going off the left or right side scores a point for the opposite player
- After each point, there's a 0.5 second delay before the ball is served
- From the game over screen, you can return to the main menu
- Press ESC during gameplay to pause

## Architecture

### Object-Oriented Design
- **State Pattern**: Game state management (Menu, Play, Pause, GameOver)
- **GameObject Hierarchy**: Base class for Paddle and Ball entities
- **RAII**: All resources managed automatically with smart pointers
- **Single-threaded**: Efficient design for 2D gameplay

### Key Components
- **Game**: Main controller with game loop, state management, and pause/resume functionality
- **GameStateBase**: Abstract base class for all game states
- **MenuState**: Main menu with game mode selection (VS AI, VS Player, Quit)
- **PlayState**: Core gameplay logic with collision detection, scoring, and mode-specific behavior
- **PauseState**: Pause menu with resume/menu options
- **GameOverState**: Winner display that shows appropriate message based on game mode
- **Renderer**: SDL2 wrapper with SDL2_ttf text rendering
- **InputHandler**: Keyboard input processing with key debouncing for precise input detection
- **AI**: Realistic opponent with reaction delays and prediction errors (VS AI mode only)
- **CollisionDetector**: Circle-rectangle collision detection
- **ScoreBoard**: Score tracking with left/right side scoring (mode-agnostic)
- **GameObject**: Base class for game entities (Paddle, Ball)
- **Paddle**: Paddle entity with movement constraints (used by both players and AI)
- **Ball**: Ball physics with spin and speed management

### Memory Management
- `std::unique_ptr` for exclusive ownership
- Raw pointers for non-owning references
- Smart pointers only - no manual `new`/`delete`
- Stack allocation for primitives

## Project Structure

```
capstone-project/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── .gitignore              # Git ignore file
├── screenshots/            # Game screenshots
│   ├── menu.png            # Main menu screenshot
│   └── game-play.png       # Gameplay screenshot
├── include/                # All header files
│   ├── Constants.h         # Game constants (speeds, sizes, colors, GameMode enum)
│   ├── Game.h              # Main game controller
│   ├── Renderer.h          # SDL2 rendering with SDL2_ttf
│   ├── InputHandler.h      # Keyboard input with debouncing
│   ├── GameObject.h        # Base class for game entities
│   ├── Paddle.h            # Paddle entity
│   ├── Ball.h              # Ball physics
│   ├── AI.h                # AI opponent
│   ├── CollisionDetector.h # Collision detection
│   ├── ScoreBoard.h        # Score tracking
│   ├── GameStateBase.h     # State base class
│   ├── MenuState.h         # Main menu state
│   ├── PlayState.h         # Main gameplay state
│   ├── PauseState.h        # Pause menu state
│   └── GameOverState.h     # Game over state
└── src/                    # All implementation files
    ├── main.cpp            # Entry point
    ├── Game.cpp            # Game loop and state management
    ├── Renderer.cpp        # SDL2 rendering implementation
    ├── InputHandler.cpp    # Input handling implementation
    ├── GameObject.cpp      # GameObject base implementation
    ├── Paddle.cpp          # Paddle movement logic
    ├── Ball.cpp            # Ball physics implementation
    ├── AI.cpp              # AI behavior implementation
    ├── CollisionDetector.cpp # Collision detection logic
    ├── ScoreBoard.cpp      # Score tracking implementation
    ├── GameStateBase.cpp   # State base implementation
    ├── MenuState.cpp       # Menu state implementation
    ├── PlayState.cpp       # Gameplay state implementation
    ├── PauseState.cpp      # Pause state implementation
    └── GameOverState.cpp   # Game over state implementation
```

## Technical Details

- **Language**: C++17
- **Graphics Library**: SDL2
- **Text Rendering**: SDL2_ttf (TrueType fonts)
- **Build System**: CMake with pkg-config
- **Frame Rate**: VSync enabled (typically 60 FPS)
- **Screen Resolution**: 800x600

## AI Behavior

The AI opponent features realistic behavior:
- **Reaction Time**: 150ms delay between decisions
- **Prediction Error**: ±50 pixels random error
- **Speed Limit**: 85% of maximum paddle speed
- **Smart Prediction**: Calculates ball trajectory with wall bounces

This creates a challenging but beatable opponent that feels human-like.

## Clean Build

To clean and rebuild:
```bash
cd build
rm -rf *
cmake ..
make
```

## Troubleshooting

### SDL2 or SDL2_ttf Not Found
- Ensure both SDL2 and SDL2_ttf are installed correctly
- On macOS: `brew install sdl2 sdl2_ttf`
- On Ubuntu: `sudo apt-get install libsdl2-dev libsdl2-ttf-dev`
- Verify pkg-config can find them: `pkg-config --modversion SDL2_ttf`

### Compilation Errors
- Verify you're using a C++17 compatible compiler
- Check CMake version (3.11.3+)
- Ensure pkg-config is installed

### Font Not Found
- The game uses system fonts (Monaco on macOS, DejaVu on Linux, Courier on Windows)
- These should be available by default on most systems

## License

This project is for educational purposes.

## Key Highlights

- **Dual Mode Design**: Single codebase supporting both AI and multiplayer modes
- **Intelligent State Management**: Pause/resume preserves game state without reconstruction
- **Clean Architecture**: Separation of headers and implementation, mode-agnostic components
- **No Memory Leaks**: RAII throughout, smart pointers only
- **Frame Rate Independent**: Delta time-based physics for consistent gameplay

## Credits

Developed as a capstone project demonstrating:
- Modern C++ practices (C++17)
- SDL2 game development with SDL2_ttf
- Object-oriented design patterns (State pattern, Inheritance, RAII)
- Proper memory management with smart pointers
- Real-time game loop implementation with delta time
- Input handling with key debouncing
- Mode-agnostic component design for flexibility
