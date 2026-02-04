# Pong Game

A classic Pong game implementation in C++ using SDL2, featuring User vs AI gameplay with realistic AI behavior.

## Features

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
- **Enter** or **Space**: Select menu option
- **ESC**: Quick resume from pause screen

### Gameplay
- **W** or **Up Arrow**: Move player paddle up
- **S** or **Down Arrow**: Move player paddle down
- **ESC**: Pause game
- **Close Window**: Quit game

## Game Rules

- The game is played to 5 points
- When a player reaches 5 points, the game over screen displays the winner
- Ball bounces off the top and bottom walls
- Ball bounces off paddles with increased speed and spin
- Ball going off the left or right side scores a point for the opposite player
- After each point, there's a 0.5 second delay before the ball is served
- From the game over screen, you can play again or return to the menu
- Press ESC during gameplay to pause

## Architecture

### Object-Oriented Design
- **State Pattern**: Game state management (Menu, Play, Pause, GameOver)
- **GameObject Hierarchy**: Base class for Paddle and Ball entities
- **RAII**: All resources managed automatically with smart pointers
- **Single-threaded**: Efficient design for 2D gameplay

### Key Components
- **Game**: Main controller with game loop and state management
- **GameStateBase**: Abstract base class for all game states
- **MenuState**: Main menu with start/quit options
- **PlayState**: Core gameplay logic with collision detection and scoring
- **PauseState**: Pause menu with resume/menu options
- **GameOverState**: Winner display with replay/menu options
- **Renderer**: SDL2 wrapper with SDL2_ttf text rendering
- **InputHandler**: Keyboard input processing with key debouncing for precise input detection
- **AI**: Realistic opponent with reaction delays and prediction errors
- **CollisionDetector**: Circle-rectangle collision detection
- **ScoreBoard**: Score tracking with win detection
- **GameObject**: Base class for game entities
- **Paddle**: Player and AI paddle with movement constraints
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
├── include/
│   └── Constants.h         # Game constants (speeds, sizes, colors)
└── src/
    ├── main.cpp            # Entry point
    ├── Game.h/cpp          # Main game controller and loop
    ├── Renderer.h/cpp      # SDL2 rendering with SDL2_ttf text
    ├── InputHandler.h/cpp  # Keyboard input with debouncing
    ├── GameObject.h/cpp    # Base class for game entities
    ├── Paddle.h/cpp        # Paddle entity with movement
    ├── Ball.h/cpp          # Ball physics with spin
    ├── AI.h/cpp            # Realistic AI opponent
    ├── CollisionDetector.h/cpp  # Collision detection
    ├── ScoreBoard.h/cpp    # Score tracking
    ├── GameStateBase.h/cpp # State base class
    ├── MenuState.h/cpp     # Main menu state
    ├── PlayState.h/cpp     # Main gameplay state
    ├── PauseState.h/cpp    # Pause menu state
    └── GameOverState.h/cpp # Game over state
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

## Credits

Developed as a capstone project demonstrating:
- Modern C++ practices (C++17)
- SDL2 game development with SDL2_ttf
- Object-oriented design patterns (State pattern, Inheritance)
- Proper memory management (RAII, smart pointers)
- Real-time game loop implementation
- Input handling with key debouncing
