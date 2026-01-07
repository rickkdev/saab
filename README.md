# SAAB - Surviving the Abyss: A Barbarian's Descent

A hardcore isometric tactical dungeon crawler built from scratch in C++20.

## Overview

SAAB is a single-player, offline dungeon crawler inspired by the manhwa "Surviving the Game as a Barbarian". The game features:

- **Permadeath**: One life per character, death deletes everything
- **Mastery-based progression**: Knowledge and skill, not stat grinding
- **Deliberate combat**: Stamina management, posture breaks, and commitment
- **Handcrafted dungeons**: Every room is authored and intentional

## Building

### Prerequisites

- **CMake** 3.20+
- **C++20 compiler**: MSVC 2022, GCC 11+, or Clang 14+
- **Git** (for FetchContent dependencies)

### Build Instructions

```bash
# Clone repository
git clone https://github.com/your-username/saab.git
cd saab

# Configure (first time will download dependencies)
cmake -B build -S .

# Build
cmake --build build

# Run
./build/Debug/saab.exe  # Windows
./build/saab            # Linux/macOS
```

### Build Options

```bash
# Release build
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release

# With Visual Studio generator
cmake -B build -S . -G "Visual Studio 17 2022"
```

## Controls

| Action | Key |
|--------|-----|
| Move | WASD / Arrow Keys |
| Light Attack | Left Mouse |
| Heavy Attack | Right Mouse |
| Dodge | Space |
| Block | Left Shift |
| Use Item | E |
| Pause | Escape |
| Inventory | Tab |
| Toggle Debug | F1 |
| Fullscreen | F11 |

## Project Structure

```
saab/
├── docs/               # Design documents
│   ├── GAME_DESIGN_SPEC.md
│   ├── TECHNICAL_SPEC.md
│   └── TODO.md
├── src/
│   ├── core/           # Application, GameLoop, Timer
│   ├── input/          # Input handling
│   ├── render/         # Rendering, shaders, sprites
│   ├── ecs/            # Entity Component System (TODO)
│   ├── combat/         # Combat systems (TODO)
│   ├── ai/             # Enemy AI (TODO)
│   ├── world/          # Rooms, dungeons (TODO)
│   └── main.cpp
├── assets/
│   ├── sprites/
│   ├── audio/
│   ├── data/
│   └── shaders/
├── CMakeLists.txt
└── README.md
```

## Dependencies

All dependencies are automatically fetched via CMake FetchContent:

| Library | Purpose |
|---------|---------|
| SDL3 | Windowing, input, audio |
| glad | OpenGL 4.5 loader |
| glm | Math (vectors, matrices) |
| EnTT | Entity Component System |
| Dear ImGui | Debug UI |
| nlohmann/json | Data serialization |
| stb_image | Image loading |

## Development Status

**Current Phase**: Core Engine (Phase 1)

- [x] Window and OpenGL context
- [x] Fixed timestep game loop
- [x] Input system
- [x] Basic sprite rendering
- [x] Debug UI (ImGui)
- [ ] Animation system
- [ ] Combat system
- [ ] Enemy AI
- [ ] Room/dungeon system

See `docs/TODO.md` for the complete development roadmap.

## License

This project is for personal/educational use. All rights reserved.

## Acknowledgments

- Inspired by the manhwa "Surviving the Game as a Barbarian"
- Combat design influenced by Dark Souls and Sekiro
- Visual style inspired by classic isometric games
