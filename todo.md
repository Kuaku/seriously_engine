# Missing Features from src_old

This document lists all features present in `src_old` that are missing in the current `src` implementation.

## Core Game Features

### Enemies
- [ ] **Enemy entities** - AI-controlled entities that chase the player
  - Basic enemy class with circular collision shape
  - Simple AI that follows player when in range (stops at 50 units)
  - Move speed of 100 units/second
  - Green color rendering
  - Dies on collision with projectiles
  - Collision with WALL, PLAYER, and PROJECTILE layers

### Projectiles
- [ ] **Projectile system** - Spawnable projectiles with physics
  - Projectile entity with velocity and direction
  - Lifetime system (2 second max lifetime)
  - Speed parameter (500 units/second default)
  - Yellow color rendering
  - Small radius (8 units)
  - Dies on collision with enemies or walls

### Spell System
- [ ] **Base spell framework** - Generic spell system with duration and cooldown
  - Abstract Spell class with duration, elapsed time tracking
  - Cooldown system with timer
  - Active state management
  - Virtual methods: onCast, onExpire, onUpdate
  - Cooldown progress tracking

### Fireball Spell
- [ ] **Fireball spell** - Projectile-based attack spell
  - Casts projectiles in the last movement direction
  - 0.5 second cooldown
  - Instant cast (0 duration)
  - Mouse click to cast
  - Spawns projectile at player position
  - Integrated with collision system

### Projectile Explosions
- [ ] **Area of effect damage** - Explosions that damage enemies in radius
  - Explosion radius of 60 units
  - Queries collision system for entities in radius
  - Damages all enemies in explosion radius
  - Triggered on projectile collision with wall or enemy

### Advanced Collision System Features
- [ ] **Raycast system** - Line-of-sight and ray queries
  - Ray vs circle collision detection
  - RayHit struct with hit point, distance, entity reference
  - Layer mask filtering for raycasts
  - Returns closest hit entity

- [ ] **Radius queries** - Get all entities within a radius
  - Circle overlap detection for multiple entities
  - Layer mask filtering
  - Returns vector of all entities in radius
  - Used for explosion damage

- [ ] **Collision layers** - Bitmask-based collision filtering
  - PLAYER, ENEMY, PROJECTILE, WALL layers
  - Per-entity collision filtering (what it collides with)
  - Bitwise operations for layer combinations

- [ ] **Advanced collision callbacks**
  - onCollision(Entity* other) - called when entities collide
  - onWallCollision() - called when entity hits tilemap wall
  - Collision filtering based on layer masks

### Mouse Input
- [ ] **Mouse button handling** - SDL mouse events for spells
  - Left click detection
  - Mouse button down events
  - Integration with spell casting

### Entity Spawning
- [ ] **Dynamic entity spawning** - Runtime enemy/projectile creation
  - spawnEnemy(x, y) function
  - spawnProjectile(position, direction, speed) function
  - Add/remove entities from collision system dynamically
  - Space key to spawn enemy at random position

### Entity Lifecycle Management
- [ ] **Automatic entity cleanup** - Remove inactive entities
  - Track active/inactive state on entities
  - Automatic removal from vectors when inactive
  - Remove from collision system when destroyed
  - Use std::remove_if for efficient cleanup

## Math/Utility
- [ ] **Vector2 math library** - Comprehensive 2D vector operations
  - Vector2 struct with x, y components
  - length() method
  - normalized() method
  - dot() product
  - Operator overloading (+, -, *)

## Rendering Improvements
- [ ] **Better circle rendering** - Filled circles instead of outline
  - Pixel-by-pixel filled circle rendering
  - Uses radius-squared for efficient point-in-circle test
  - More visible entities compared to current outline rendering

## Input Enhancements
- [ ] **Space key binding** - Additional input for debugging/testing
  - Space key spawns enemy at random position
  - Useful for testing without manual enemy placement

## Architecture Differences to Consider

### Object-Oriented Entity System (src_old)
- Entity base class with inheritance (Player, Enemy, Projectile)
- Virtual methods for polymorphic behavior
- Direct entity-to-entity references (e.g., Enemy stores Player*)
- Simpler for small games but less data-oriented

### vs. Current ECS System (src)
- Component-based with no entity inheritance
- More scalable and cache-friendly
- Better separation of data and logic
- Some features may need adaptation to ECS patterns

## Implementation Notes

When porting features from `src_old` to `src`, consider:

1. **Enemies**: Create Enemy component or use RuntimeComponent with AI behavior
2. **Projectiles**: Create Projectile component with lifetime tracking
3. **Spells**: Adapt spell system to work with ECS - could be components or runtime systems
4. **Collision Layers**: Current implementation uses uint64_t masks, compatible with src_old approach
5. **Vector2**: Could add utility header with Vector2 struct for cleaner math
6. **Raycasts**: Add methods to CollisionSystem or create new utility system
7. **Mouse Input**: Add SDL mouse event handling to main game loop or input system
8. **Entity Spawning**: Create factory functions that build entities with appropriate components

## Priority Recommendations

High Priority (Core Gameplay):
1. Enemies (makes the game interactive)
2. Projectile system and fireball spell
3. Mouse input handling
4. Entity spawning/cleanup

Medium Priority (Game Feel):
1. Projectile explosions
2. Spell system framework
3. Better circle rendering
4. Vector2 math utilities

Low Priority (Advanced Features):
1. Raycast system
2. Radius queries
3. Additional collision callbacks
