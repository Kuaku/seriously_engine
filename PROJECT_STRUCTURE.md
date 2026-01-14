# Project Structure

This document explains the organization of the codebase.

## Directory Layout

```
src/
├── main.cpp              - Entry point (minimal)
├── game.hpp/cpp          - Main game loop and state management
├── player.hpp/cpp        - Player entity and controls
├── enemy.hpp             - Enemy AI
├── projectile.hpp        - Projectile behavior
├── spells.hpp/cpp        - Spell system (Dash, Fireball)
├── camera.hpp            - Camera follow system
├── entity.hpp            - Base entity class
├── collision_system.hpp  - Collision detection and resolution
├── collision_types.hpp   - Collision layer definitions
├── tile_map.hpp          - Tile-based world map
└── basic_types.hpp       - Vector2 math utilities
```

## Core Components

### Main Entry Point
- **main.cpp** - Minimal entry point that creates and initializes the game

### Game Management
- **game.hpp/cpp** - Manages the entire game state
  - Owns all entities (player, enemies, projectiles)
  - Handles game loop (input, update, render)
  - Manages systems (collision, camera, tilemap)

### Entities
All entities inherit from the `Entity` base class:

- **player.hpp/cpp** - Player character
  - WASD movement with acceleration and friction
  - Dash spell (Left Shift)
  - Fireball spell (Left Click)

- **enemy.hpp** - Enemy entities
  - Simple AI that chases player
  - Stops at close range

- **projectile.hpp** - Fireball projectiles
  - Flies in a direction
  - Explodes on impact with enemies or walls
  - Area damage on explosion

### Spell System
- **spells.hpp/cpp** - Base spell class and implementations
  - **Spell** - Base class with cooldown and duration
  - **DashSpell** - Quick dash in movement direction
  - **FireballSpell** - Shoots projectile toward mouse cursor

### Systems
- **collision_system.hpp** - Handles entity vs entity and entity vs wall collisions
- **camera.hpp** - Follows the player smoothly
- **tile_map.hpp** - Grid-based world with walls

### Math & Types
- **basic_types.hpp** - Vector2 math (addition, normalization, etc.)
- **collision_types.hpp** - Collision layer bitmask system

## Controls

- **WASD** - Move player
- **Left Shift** - Dash
- **Left Click** - Cast fireball toward mouse
- **Space** - Spawn test enemy

## How It Works

1. **main.cpp** creates a Game instance and calls initialize()
2. **Game::initialize()** sets up SDL, creates player, spawns initial enemies
3. Game loop runs via Emscripten:
   - **handleInput()** - Process keyboard/mouse
   - **update()** - Update all entities, check collisions
   - **render()** - Draw everything to screen

## Adding New Features

### Adding a New Spell
1. Create new spell class in `spells.hpp` inheriting from `Spell`
2. Implement `onCast()`, `onUpdate()`, `onExpire()` methods
3. Add spell instance to Player class
4. Add keybinding in `Game::handleInput()`

### Adding a New Entity Type
1. Create new header file (e.g., `boss.hpp`)
2. Inherit from `Entity` base class
3. Implement `update()` and `render()` methods
4. Add to Game's entity list
5. Register with collision system

## Build System

The project uses Emscripten to compile to WebAssembly:
- **build.bat** - Automatically finds all .cpp files in src/
- Output: `build/game.js`, `build/game.wasm`, `build/index.html`
