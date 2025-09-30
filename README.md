# Agario - Space-Themed Multiplayer Game

A space-themed multiplayer game inspired by Agar.io where players control collections of planets that compete to be the biggest. Players can devour each other, eat pellets, and use special abilities to gain an advantage.


##  Quick Start

### Prerequisites

This game requires two main tools to build and run:

1. **Emscripten SDK** - For compiling C code to WebAssembly
2. **SDL2 Development Libraries** - For graphics and input handling

### Installation Guide

#### macOS

1. **Install Homebrew** (if not already installed):
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

2. **Install SDL2**:
   ```bash
   brew install sdl2
   ```

3. **Install Emscripten**:
   ```bash
   # Download and extract Emscripten
   curl -L https://github.com/emscripten-core/emsdk/releases/download/3.1.57/emsdk-3.1.57-mac.tar.gz | tar -xz
   
   # Navigate to the emsdk directory
   cd emsdk-3.1.57
   
   # Install and activate Emscripten
   ./emsdk install latest
   ./emsdk activate latest
   
   # Add Emscripten to your PATH (add this to your ~/.zshrc or ~/.bash_profile)
   echo 'source "'$(pwd)'/emsdk_env.sh"' >> ~/.zshrc
   source ~/.zshrc
   ```

#### Linux (Ubuntu/Debian)

1. **Install SDL2**:
   ```bash
   sudo apt update
   sudo apt install libsdl2-dev
   ```

2. **Install Emscripten**:
   ```bash
   # Download and extract Emscripten
   wget https://github.com/emscripten-core/emsdk/releases/download/3.1.57/emsdk-3.1.57-linux.tar.gz
   tar -xzf emsdk-3.1.57-linux.tar.gz
   
   # Navigate to the emsdk directory
   cd emsdk-3.1.57
   
   # Install and activate Emscripten
   ./emsdk install latest
   ./emsdk activate latest
   
   # Add Emscripten to your PATH (add this to your ~/.bashrc)
   echo 'source "'$(pwd)'/emsdk_env.sh"' >> ~/.bashrc
   source ~/.bashrc
   ```

#### Windows (WSL recommended)

1. **Install WSL2** and Ubuntu
2. Follow the Linux instructions above

### Building the Game

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd game-maltese
   ```

2. **Build the game**:
   ```bash
   make game
   ```

3. **Start the web server**:
   ```bash
   make server
   ```

4. **Open your browser** and navigate to the URL shown in the terminal (typically `http://localhost:8000/bin/game.html`)

## How to Play

### Game Objective
Maximize your score by growing your planets through eating pellets and devouring other players. The goal is to become the largest collection of planets on the field.

### Controls

| Action | Player 1 | Player 2 |
|--------|----------|----------|
| Movement | WASD | Arrow Keys |
| Split | Space | Right Shift |
| Eject | E | Enter |

### Gameplay Mechanics

#### Movement
- Use WASD (Player 1) or Arrow Keys (Player 2) to move your planets
- Larger planets move slower than smaller ones
- Your planets repel each other when they overlap
- Planets bounce off walls with strong repulsion

#### Eating Pellets
- Small circular pellets spawn randomly across the map
- Drive your planets into pellets to eat them and grow larger
- Larger radius = more mass = higher score

#### Devouring Other Players
- When your planet significantly overlaps another player's planet, you devour them
- All their mass transfers to you - this is the fastest way to grow!
- Be careful not to get devoured yourself

#### Special Abilities

**Split** (Space/Right Shift):
- Divides each of your planets into two smaller planets
- One planet shoots forward while the other stays in place
- Useful for chasing smaller players or increasing movement speed
- Planets automatically recombine after some time

**Eject** (E/Enter):
- Shoots pellets from each of your planets in the direction you're moving
- Reduces your mass but can be used tactically
- Lure smaller players or reduce mass to escape larger ones

#### Viruses
- Stationary objects that split planets when eaten
- Can grow larger if you eject pellets into them
- Avoid viruses if your planets are larger than them!

#### Bots
- **Dumb Bots**: Move randomly, good for practice
- **Smart Bots**: Use all abilities and target players/food strategically

## 🛠️ Development

### Project Structure
```
game-maltese/
├── assets/          # Game sprites and fonts
├── demo/            # Main game code
├── include/         # Header files
├── library/         # Implementation files
├── out/             # Compiled object files
├── bin/             # Final executables
└── ref/             # Reference implementations
```

### Building Options

- **Debug build** (default): `make game` - includes address sanitizer for debugging
- **Release build**: `make NO_ASAN=true game` - optimized for performance
- **Clean build**: `make clean` - removes all compiled files

### Troubleshooting

**"sdl2-config: Command not found"**
- Install SDL2 development libraries (see installation guide above)

**"emcc: No such file or directory"**
- Install and activate Emscripten SDK (see installation guide above)
- Make sure to source the emsdk environment: `source emsdk_env.sh`

**Game won't load in browser**
- Ensure the web server is running (`make server`)
- Check browser console for WebAssembly errors
- Try a different browser (Chrome/Firefox recommended)

**Build errors**
- Run `make clean` and try building again
- Check that all dependencies are properly installed




### Future Enhancements
- Start menu and pause functionality
- Power-ups (speed boost, radius boost)
- Shoot ability for long-range attacks
- Suck ability for gravitational effects
- Enhanced GUI and game menus

## Technical Details

This game is built using:
- **C programming language** for game logic
- **Emscripten** for WebAssembly compilation
- **SDL2** for graphics, input, and audio
- **Physics simulation** with custom force calculations
- **Web browser** as the runtime environment

The game uses a component-based architecture with separate modules for:
- Player management
- Collision detection
- Force calculations
- Asset loading and rendering
- Scene management

## Contributing

This is a student project for Caltech CS3. Feel free to fork and experiment with the code!

## 📄 License

This project is part of academic coursework. Please respect the educational context.
