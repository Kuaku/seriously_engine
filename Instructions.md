# Seriously Engine - Developer Guide

## Table of Contents
1. [Architecture Overview](#architecture-overview)
2. [Core Components](#core-components)
3. [How Components Interact](#how-components-interact)
4. [Getting Started](#getting-started)
5. [Usage Examples](#usage-examples)
6. [Extending the Engine](#extending-the-engine)

---

## Architecture Overview

Seriously Engine is a lightweight 2D game engine built with an **Entity Component System (ECS)** architecture. It uses SDL2 for rendering and compiles to WebAssembly via Emscripten.

### Key Design Principles
- **Data-Oriented Design**: Components are stored in tightly-packed arrays for cache efficiency
- **Extensibility**: Register custom components, systems, and renderers without modifying engine code
- **Flexibility**: Swap entire rendering pipelines by registering different systems
- **Type Safety**: Template-based API prevents type errors at compile time

---

## Core Systems

The engine includes the following built-in systems:
- **RuntimeSystem** (Priority 5,0): Executes RuntimeComponent callbacks for custom game logic
- **PhysicsSystem** (Priority 5,5): Applies velocity to transforms
- **CollisionSystem** (Priority 6,0): Resolves collisions between hitboxes and tilemaps
- **AreaTriggerSystem** (Priority 7,0): Detects entities entering/exiting trigger zones
- **SimpleRenderSystem** (Priority 10,0): Renders all registered component types

## Core Components

### 1. **Engine** (`src/engine/core/engine.hpp`)
The main orchestrator that owns and coordinates all subsystems.

**Responsibilities:**
- Initializes SDL window and renderer
- Manages the game loop with fixed timestep (60 FPS)
- Provides API for entity and component operations
- Registers core components and systems in `core()`

**Key Methods:**
```cpp
void core()                           // Register components & systems
void initialize(width, height, title) // Setup SDL window
void run()                            // Start game loop
Entity createEntity()                 // Create new entity
void addComponent<T>(entity, comp)    // Add component to entity
T& getComponent<T>(entity)            // Get component from entity
```

### 2. **Entity Manager** (`src/engine/ecs/entity_manager.hpp`)
Manages entity lifecycle using versioned handles.

**How it works:**
- Entities are `std::pair<EntityID, EntityVersion>`
- Uses free list for efficient ID reuse
- Version numbers prevent stale entity references

**Example:**
```cpp
Entity player = engine.createEntity();  // {id: 0, version: 0}
engine.destroyEntity(player);           // Mark for reuse, increment version
Entity enemy = engine.createEntity();   // {id: 0, version: 1} - reuses ID
```

### 3. **Component Manager** (`src/engine/ecs/component_manager.hpp`)
Central storage for all component data.

**Features:**
- Type-indexed component arrays using `std::type_index`
- 64-bit bitmask per entity for fast component membership checks
- Dense packed storage for cache-friendly iteration

**How it works:**
```cpp
// Registration creates a ComponentArray<T> and assigns a type ID
componentManager.registerComponent<TransformComponent>();

// Components stored in packed arrays, mapped by entity ID
componentManager.addComponent(entity, TransformComponent{x: 10, y: 20});

// Fast lookup via bitmask check + array index
if (componentManager.hasComponent<TransformComponent>(entity)) {
    auto& transform = componentManager.getComponent<TransformComponent>(entity);
}
```

### 4. **Component Arrays** (`src/engine/ecs/component_array.hpp`)
Dense packed storage for a single component type.

**Storage Structure:**
- `components`: Tightly-packed array of component data
- `entityToIndex`: Maps entity ID → component index
- `indexToEntity`: Maps component index → entity

**Benefits:**
- Iteration is cache-friendly (linear memory access)
- Removal uses swap-and-pop (O(1) operation)
- No memory fragmentation

### 5. **System Manager** (`src/engine/ecs/system_manager.hpp`)
Executes systems in priority order.

**Priority System:**
- Systems have `{major, minor}` priority
- Lower numbers execute first
- Systems are grouped by major priority, sorted by minor within groups

**Execution Phases:**
1. `initSystems()` - Called once after SDL initialization
2. `updateSystems()` - Called every fixed timestep (logic updates)
3. `renderSystems()` - Called every frame (rendering)

**Example Priorities:**
```cpp
RuntimeSystem:        {major: 5, minor: 0}  // Game logic
PhysicsSystem:        {major: 5, minor: 5}  // Physics (after runtime logic)
CollisionSystem:      {major: 6, minor: 0}  // Collision resolution
AreaTriggerSystem:    {major: 7, minor: 0}  // Area trigger detection
SimpleRenderSystem:   {major: 10, minor: 0} // Rendering (after all logic)
```

### 6. **Render System** (`src/engine/systems/simple_render_system.hpp`)
Flexible, extensible rendering pipeline.

**How it works:**
1. Finds first active `Camera2DComponent`
2. Builds `RenderContext` with camera/viewport info
3. Gathers all entities with registered renderable components + `TransformComponent`
4. Sorts entities by Z-coordinate (and Y if Y-sorting enabled)
5. Calls registered renderer for each entity

**Registration:**
```cpp
auto renderSystem = std::make_unique<SimpleRenderSystem>();
renderSystem->registerRenderHandler<ShapeRenderComponent>(
    std::make_unique<ShapeComponentRenderer>()
);
```

### 7. **Physics System** (`src/engine/systems/physics_system.hpp`)
Applies velocity to entity transforms.

**How it works:**
1. Iterates all entities with `VelocityComponent`
2. Requires `TransformComponent` to apply movement
3. Uses total velocity (movement + force) via `getTotalVx()` and `getTotalVy()`
4. Updates transform position each frame

**VelocityComponent Design:**
```cpp
class VelocityComponent {
    float vx, vy;           // Movement velocity (subject to maxSpeed clamping)
    float forceVx, forceVy; // Force velocity (NOT clamped - for dash, knockback)
    float maxSpeed;         // Maximum speed for movement (0 = unlimited)

    float getTotalVx() const { return vx + forceVx; }
    float getTotalVy() const { return vy + forceVy; }
};
```

**Why separate force velocity?**
- Movement velocity (`vx`, `vy`) is clamped to `maxSpeed` for normal movement
- Force velocity (`forceVx`, `forceVy`) bypasses clamping for dashes, knockback, etc.
- This allows powerful movement abilities without being limited by normal max speed
- Force velocity decays with friction naturally after application

### 8. **Collision System** (`src/engine/systems/collision_system.hpp`)
Resolves collisions between hitboxes and tilemaps using MTV (Minimum Translation Vector).

**Collision Types:**
1. **Entity-Entity**: Pushes both entities 50% apart
2. **Entity-Tilemap**: Pushes entity 100% out of solid tiles

**Features:**
- Collision masks (64-bit) for layer filtering
- Shape support: Circle, Rectangle, Tilemap
- MTV-based separation prevents overlap
- Callbacks: `onCollisionEnter`, `onCollisionStay`, `onCollisionExit`

**Usage:**
```cpp
HitboxComponent hitbox;
hitbox.shape = CIRCLE;
hitbox.radius = 16.0f;
hitbox.collisionMask = 0xFFFFFFFFFFFFFFFF; // Collides with everything

hitbox.onCollisionEnter = [](Engine& engine, Entity self, Entity other) {
    printf("Collision started!\n");
};
```

### 9. **Area Trigger System** (`src/engine/systems/area_trigger_system.hpp`)
Detects when entities enter/exit trigger zones without physical collision.

**Features:**
- Non-blocking overlap detection
- Tile-based and entity-based triggers
- Callbacks: `onTriggerEnter`, `onTriggerStay`, `onTriggerExit`
- Per-tile trigger callbacks in TileMapComponent

**Usage:**
```cpp
AreaTriggerComponent trigger;
trigger.shape = RECTANGLE;
trigger.width = 100.0f;
trigger.height = 100.0f;
trigger.triggerMask = 0xFFFFFFFFFFFFFFFF; // Triggers on everything

trigger.onTriggerEnter = [](Engine& engine, Entity self, Entity other) {
    printf("Entity entered trigger zone!\n");
};
```

### 10. **Render Context** (`src/engine/renderer/simple_renderer.hpp`)
Data structure passed to all component renderers.

**Contains:**
- SDL renderer pointer
- Camera position, zoom, entity reference
- Viewport and screen dimensions
- Scale factors for viewport-to-screen mapping

**Helper Functions:**
```cpp
context.worldToScreen(worldX, worldY, screenX, screenY);  // Transform coordinates
float screenSize = context.worldToScreenScale(worldSize); // Scale dimensions
```

---

## How Components Interact

### Game Loop Flow
```
┌─────────────────────────────────────────────────────┐
│ Engine::onRun() - Called every browser frame        │
└─────────────────────────────────────────────────────┘
                        │
                        ↓
        ┌───────────────────────────────┐
        │ Poll SDL events (quit, etc.)  │
        └───────────────────────────────┘
                        │
                        ↓
        ┌───────────────────────────────────────┐
        │ Calculate deltaTime since last frame  │
        │ Add to accumulator                    │
        └───────────────────────────────────────┘
                        │
                        ↓
        ┌─────────────────────────────────────────┐
        │ While accumulator >= targetFrameTime:   │
        │   SystemManager.updateSystems()         │
        │     → RuntimeSystem.update()            │
        │        → Calls onUpdate() on all        │
        │          RuntimeComponents              │
        │   accumulator -= targetFrameTime        │
        └─────────────────────────────────────────┘
                        │
                        ↓
        ┌───────────────────────────────────┐
        │ Clear screen (black)              │
        └───────────────────────────────────┘
                        │
                        ↓
        ┌─────────────────────────────────────────┐
        │ SystemManager.renderSystems()           │
        │   → SimpleRenderSystem.render()         │
        │      1. Find active camera              │
        │      2. Build RenderContext             │
        │      3. Gather renderable entities      │
        │      4. Sort by z (and y if enabled)    │
        │      5. Call renderer for each entity   │
        │         → ShapeComponentRenderer        │
        └─────────────────────────────────────────┘
                        │
                        ↓
        ┌───────────────────────────────┐
        │ SDL_RenderPresent()           │
        └───────────────────────────────┘
```

### Entity Component Interaction
```
┌──────────────────────────────────────────────────────────┐
│ Entity {id: 5, version: 2}                               │
└──────────────────────────────────────────────────────────┘
                        │
        ┌───────────────┼───────────────┐
        ↓               ↓               ↓
┌──────────────┐ ┌──────────────┐ ┌──────────────┐
│ Transform    │ │ ShapeRender  │ │ Runtime      │
│ Component    │ │ Component    │ │ Component    │
├──────────────┤ ├──────────────┤ ├──────────────┤
│ x: 100       │ │ shape: CIRCLE│ │ onUpdate()   │
│ y: 200       │ │ radius: 10   │ │ onInit()     │
│ z: 0         │ │ r,g,b,a: ... │ │              │
│ rotation: 0  │ │              │ │              │
└──────────────┘ └──────────────┘ └──────────────┘
```

### Component Registration & Storage
```
ComponentManager
├─ componentTypeMap: std::unordered_map<type_index, int>
│  ├─ type_index(TransformComponent) → 0
│  ├─ type_index(ShapeRenderComponent) → 1
│  └─ type_index(RuntimeComponent) → 2
│
├─ componentArrays: vector<unique_ptr<IComponentArray>>
│  ├─ [0] → ComponentArray<TransformComponent>
│  │         components: [Transform, Transform, ...]
│  │         entityToIndex: [entity→index mapping]
│  │         indexToEntity: [index→entity mapping]
│  │
│  ├─ [1] → ComponentArray<ShapeRenderComponent>
│  └─ [2] → ComponentArray<RuntimeComponent>
│
└─ entityComponentMasks: vector<uint64_t>
   ├─ [0] → 0b000 (entity 0 has no components)
   ├─ [5] → 0b111 (entity 5 has components 0, 1, 2)
   └─ [7] → 0b001 (entity 7 has only component 0)
```

---

## Getting Started

### Building the Engine

```bash
# Build for web (Emscripten)
build.bat

# Output: build/game.js, build/game.wasm, build/index.html
```

### Minimal Example

```cpp
#include "engine/seriously.hpp"

int main() {
    Engine engine;

    // Register core components and systems
    engine.core();

    // Initialize window
    engine.initialize(800, 600, "My Game");

    // Run game loop
    engine.run();

    return 0;
}
```

---

## Usage Examples

### Example 1: Creating a Simple Entity

```cpp
#include "engine/seriously.hpp"

int main() {
    Engine engine;
    engine.core();
    engine.initialize(800, 600, "Simple Entity");

    // Create a camera (required for rendering)
    Entity camera = engine.createEntity();
    Camera2DComponent cam;
    cam.active = true;
    cam.zoom = 1.0f;
    cam.viewportWidth = 800.0f;
    cam.viewportHeight = 600.0f;
    engine.addComponent(camera, cam);

    // Add transform to camera
    TransformComponent camTransform;
    camTransform.x = 0.0f;
    camTransform.y = 0.0f;
    camTransform.z = 0.0f;
    engine.addComponent(camera, camTransform);

    // Create a red circle at (100, 100)
    Entity circle = engine.createEntity();

    TransformComponent transform;
    transform.x = 100.0f;
    transform.y = 100.0f;
    transform.z = 0.0f;
    engine.addComponent(circle, transform);

    ShapeRenderComponent shape;
    shape.shape = CIRCLE;
    shape.radius = 50.0f;
    shape.r = 1.0f;  // Red
    shape.g = 0.0f;
    shape.b = 0.0f;
    shape.a = 1.0f;
    engine.addComponent(circle, shape);

    engine.run();
    return 0;
}
```

### Example 2: Creating Custom Behavior with RuntimeComponent

`RuntimeComponent` uses std::function callbacks instead of virtual methods to avoid object slicing:

```cpp
int main() {
    Engine engine;
    engine.core();
    engine.initialize(800, 600, "Circle Movement");

    // Create camera
    Entity camera = engine.createEntity();
    engine.addComponent(camera, Camera2DComponent{
        .active = true, .zoom = 1.0f,
        .viewportWidth = 800.0f, .viewportHeight = 600.0f
    });
    engine.addComponent(camera, TransformComponent{});

    // Create moving entity
    Entity mover = engine.createEntity();
    engine.addComponent(mover, TransformComponent{.x = 400, .y = 300, .z = 0});
    engine.addComponent(mover, ShapeRenderComponent{
        .shape = CIRCLE, .radius = 20, .r = 0, .g = 1, .b = 0, .a = 1
    });

    // Add custom behavior using RuntimeComponent with lambda
    RuntimeComponent behavior;
    behavior.onUpdate = [angle = 0.0f](Engine& engine, Entity entity, float deltaTime) mutable {
        angle += 2.0f * deltaTime; // Rotate at 2 radians per second

        auto& transform = engine.getComponent<TransformComponent>(entity);
        transform.x = 400.0f + cos(angle) * 100.0f; // Circle movement
        transform.y = 300.0f + sin(angle) * 100.0f;
    };
    engine.addComponent(mover, behavior);

    engine.run();
    return 0;
}
```

**Alternative: Helper Function Pattern**
For complex behaviors, create a helper function that returns a configured RuntimeComponent:

```cpp
RuntimeComponent createCircleMovement(float centerX, float centerY, float radius, float speed) {
    RuntimeComponent component;

    // Capture state in lambda
    component.onUpdate = [centerX, centerY, radius, speed, angle = 0.0f]
                        (Engine& engine, Entity entity, float deltaTime) mutable {
        angle += speed * deltaTime;

        auto& transform = engine.getComponent<TransformComponent>(entity);
        transform.x = centerX + cos(angle) * radius;
        transform.y = centerY + sin(angle) * radius;
    };

    return component;
}

// Usage:
engine.addComponent(mover, createCircleMovement(400, 300, 100, 2.0f));
```

### Example 3: Layered Rendering with Z-Sorting

```cpp
int main() {
    Engine engine;
    engine.core();
    engine.initialize(800, 600, "Layered Rendering");

    // Create camera
    Entity camera = engine.createEntity();
    engine.addComponent(camera, Camera2DComponent{
        .active = true, .zoom = 1.0f,
        .viewportWidth = 800.0f, .viewportHeight = 600.0f
    });
    engine.addComponent(camera, TransformComponent{});

    // Background layer (z = 0)
    Entity background = engine.createEntity();
    engine.addComponent(background, TransformComponent{.x = 400, .y = 300, .z = 0});
    engine.addComponent(background, ShapeRenderComponent{
        .shape = RECTANGLE, .width = 600, .height = 400,
        .r = 0.2f, .g = 0.2f, .b = 0.8f, .a = 1.0f
    });

    // Middle layer (z = 1)
    Entity middle = engine.createEntity();
    engine.addComponent(middle, TransformComponent{.x = 400, .y = 300, .z = 1});
    engine.addComponent(middle, ShapeRenderComponent{
        .shape = CIRCLE, .radius = 100,
        .r = 1.0f, .g = 1.0f, .b = 0.0f, .a = 1.0f
    });

    // Foreground layer (z = 2)
    Entity foreground = engine.createEntity();
    engine.addComponent(foreground, TransformComponent{.x = 400, .y = 300, .z = 2});
    engine.addComponent(foreground, ShapeRenderComponent{
        .shape = CIRCLE, .radius = 50,
        .r = 1.0f, .g = 0.0f, .b = 0.0f, .a = 1.0f
    });

    engine.run();
    return 0;
}
```

### Example 4: Y-Sorting for Top-Down Games

```cpp
int main() {
    Engine engine;
    engine.core();
    engine.initialize(800, 600, "Top-Down Y-Sort");

    // Enable Y-sorting mode
    engine.setYSorting(true);

    // Create camera
    Entity camera = engine.createEntity();
    engine.addComponent(camera, Camera2DComponent{
        .active = true, .zoom = 1.0f,
        .viewportWidth = 800.0f, .viewportHeight = 600.0f
    });
    engine.addComponent(camera, TransformComponent{});

    // Create entities at different Y positions
    // All have same Z, so they'll be sorted by Y

    // Top entity (rendered first, behind)
    Entity top = engine.createEntity();
    engine.addComponent(top, TransformComponent{.x = 400, .y = 100, .z = 0});
    engine.addComponent(top, ShapeRenderComponent{
        .shape = CIRCLE, .radius = 30, .r = 1, .g = 0, .b = 0, .a = 1
    });

    // Middle entity
    Entity mid = engine.createEntity();
    engine.addComponent(mid, TransformComponent{.x = 400, .y = 300, .z = 0});
    engine.addComponent(mid, ShapeRenderComponent{
        .shape = CIRCLE, .radius = 30, .r = 0, .g = 1, .b = 0, .a = 1
    });

    // Bottom entity (rendered last, in front)
    Entity bot = engine.createEntity();
    engine.addComponent(bot, TransformComponent{.x = 400, .y = 500, .z = 0});
    engine.addComponent(bot, ShapeRenderComponent{
        .shape = CIRCLE, .radius = 30, .r = 0, .g = 0, .b = 1, .a = 1
    });

    engine.run();
    return 0;
}
```

### Example 5: Physics-Based Player Movement with Dash

This example shows how to create a player with acceleration/friction physics and a dash ability:

```cpp
// Create player entity
Entity player = engine.createEntity();

// Transform
TransformComponent transform;
transform.x = 400.0f;
transform.y = 300.0f;
transform.z = 1.0f;
engine.addComponent(player, transform);

// Visual - red circle
ShapeRenderComponent shape;
shape.shape = CIRCLE;
shape.radius = 16.0f;
shape.r = 1.0f;
shape.g = 0.0f;
shape.b = 0.0f;
shape.a = 1.0f;
engine.addComponent(player, shape);

// Hitbox for collision
HitboxComponent hitbox;
hitbox.shape = CIRCLE;
hitbox.radius = 16.0f;
hitbox.collisionMask = 0xFFFFFFFFFFFFFFFF;
engine.addComponent(player, hitbox);

// Velocity for physics
VelocityComponent velocity;
velocity.vx = 0.0f;
velocity.vy = 0.0f;
velocity.maxSpeed = 200.0f; // Max normal movement speed
engine.addComponent(player, velocity);

// Player movement component (custom data)
PlayerMovementComponent movement;
movement.maxSpeed = 200.0f;
movement.acceleration = 1500.0f;
movement.friction = 15.0f;
engine.addComponent(player, movement);

// Dash ability
DashAbilityComponent dash;
dash.dashForce = 2000.0f;  // Much faster than normal movement!
dash.dashDuration = 0.1f;
dash.cooldown = 1.0f;
engine.addComponent(player, dash);

// Runtime component for player logic
RuntimeComponent controller;
controller.onUpdate = [](Engine& engine, Entity entity, float deltaTime) {
    auto& velocity = engine.getComponent<VelocityComponent>(entity);
    auto& movement = engine.getComponent<PlayerMovementComponent>(entity);
    auto& dash = engine.getComponent<DashAbilityComponent>(entity);

    // Update dash timers
    if (dash.cooldownTimer > 0.0f) dash.cooldownTimer -= deltaTime;
    if (dash.isActive) {
        dash.activeTimer -= deltaTime;
        if (dash.activeTimer <= 0.0f) dash.isActive = false;
    }

    // Handle dash input (Left Shift)
    const Uint8* keyState = SDL_GetKeyboardState(nullptr);
    if (keyState[SDL_SCANCODE_LSHIFT] && dash.cooldownTimer <= 0.0f && !dash.isActive) {
        dash.isActive = true;
        dash.activeTimer = dash.dashDuration;
        dash.cooldownTimer = dash.cooldown;

        // Apply to FORCE velocity (not clamped by maxSpeed)
        velocity.forceVx = movement.lastDirX * dash.dashForce;
        velocity.forceVy = movement.lastDirY * dash.dashForce;
    }

    // During dash, only apply friction to force velocity
    if (dash.isActive) {
        velocity.forceVx *= std::pow(1.0f / 5.0f, deltaTime);
        velocity.forceVy *= std::pow(1.0f / 5.0f, deltaTime);
        return;
    }

    // Always decay force velocity
    velocity.forceVx *= std::pow(1.0f / 5.0f, deltaTime);
    velocity.forceVy *= std::pow(1.0f / 5.0f, deltaTime);

    // Normal WASD movement
    float inputX = 0.0f, inputY = 0.0f;
    if (keyState[SDL_SCANCODE_W]) inputY += 1.0f;
    if (keyState[SDL_SCANCODE_S]) inputY -= 1.0f;
    if (keyState[SDL_SCANCODE_A]) inputX -= 1.0f;
    if (keyState[SDL_SCANCODE_D]) inputX += 1.0f;

    // Normalize diagonal movement
    if (inputX != 0.0f || inputY != 0.0f) {
        float length = std::sqrt(inputX * inputX + inputY * inputY);
        inputX /= length;
        inputY /= length;
        movement.lastDirX = inputX;
        movement.lastDirY = inputY;
    }

    // Apply acceleration
    velocity.vx += inputX * movement.acceleration * deltaTime;
    velocity.vy += inputY * movement.acceleration * deltaTime;

    // Apply friction
    velocity.vx *= std::pow(1.0f / movement.friction, deltaTime);
    velocity.vy *= std::pow(1.0f / movement.friction, deltaTime);

    // Clamp movement velocity to maxSpeed
    float speed = std::sqrt(velocity.vx * velocity.vx + velocity.vy * velocity.vy);
    if (speed > movement.maxSpeed) {
        float scale = movement.maxSpeed / speed;
        velocity.vx *= scale;
        velocity.vy *= scale;
    }
};
engine.addComponent(player, controller);
```

**Key Points:**
- Movement velocity (`vx`/`vy`) is clamped to `maxSpeed` (200)
- Dash force (`forceVx`/`forceVy`) is NOT clamped and can reach 2000
- `PhysicsSystem` uses `getTotalVx()` to sum both velocities
- Dash feels fast and impactful despite low normal max speed

### Example 6: Camera Following an Entity

```cpp
class CameraFollowComponent : public RuntimeComponent
{
public:
    Entity target;
    float smoothing = 5.0f;

    void onUpdate(Engine& engine, Entity entity, float deltaTime) override {
        auto& cameraTransform = engine.getComponent<TransformComponent>(entity);
        auto& targetTransform = engine.getComponent<TransformComponent>(target);

        // Smooth lerp to target position
        cameraTransform.x += (targetTransform.x - cameraTransform.x) * smoothing * deltaTime;
        cameraTransform.y += (targetTransform.y - cameraTransform.y) * smoothing * deltaTime;
    }
};

// In main:
// Register the component
engine.getComponentManager().registerComponent<CameraFollowComponent>();

// Create player
Entity player = engine.createEntity();
engine.addComponent(player, TransformComponent{.x = 400, .y = 300});
engine.addComponent(player, ShapeRenderComponent{
    .shape = CIRCLE, .radius = 20, .r = 1, .g = 0, .b = 0, .a = 1
});

// Create camera that follows player
Entity camera = engine.createEntity();
engine.addComponent(camera, TransformComponent{.x = 400, .y = 300});
engine.addComponent(camera, Camera2DComponent{
    .active = true, .zoom = 1.0f,
    .viewportWidth = 800.0f, .viewportHeight = 600.0f
});
CameraFollowComponent follow;
follow.target = player;
follow.smoothing = 5.0f;
engine.addComponent(camera, follow);
```

---

## Extending the Engine

### Creating a Custom Component Renderer

Let's create a renderer for a hypothetical `SpriteComponent`:

**1. Define the component:**
```cpp
// src/engine/components/sprite_component.hpp
#pragma once
#include <string>

class SpriteComponent
{
public:
    std::string texturePath;
    float width = 32.0f;
    float height = 32.0f;
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
    float a = 1.0f;
};
```

**2. Create the renderer:**
```cpp
// src/engine/renderer/sprite_component_renderer.hpp
#pragma once
#include "simple_renderer.hpp"
#include "../components/sprite_component.hpp"

class SpriteComponentRenderer : public SimpleComponentRenderer<SpriteComponent>
{
public:
    SpriteComponentRenderer() = default;
    ~SpriteComponentRenderer() override = default;

    void renderComponent(const RenderContext& context, Engine& engine,
                        Entity entity, SpriteComponent& sprite) override;

private:
    // Cache loaded textures
    std::unordered_map<std::string, SDL_Texture*> textureCache;
};
```

**3. Implement the renderer:**
```cpp
// src/engine/renderer/sprite_component_renderer.cpp
#include "sprite_component_renderer.hpp"
#include "../core/engine.hpp"
#include "../components/transform_component.hpp"
#include <SDL2/SDL_image.h>

void SpriteComponentRenderer::renderComponent(const RenderContext& context,
                                               Engine& engine,
                                               Entity entity,
                                               SpriteComponent& sprite)
{
    ComponentManager& cm = engine.getComponentManager();

    if (!cm.hasComponent<TransformComponent>(entity)) {
        return;
    }

    TransformComponent& transform = cm.getComponent<TransformComponent>(entity);

    // Load texture if not cached
    SDL_Texture* texture = nullptr;
    auto it = textureCache.find(sprite.texturePath);
    if (it == textureCache.end()) {
        SDL_Surface* surface = IMG_Load(sprite.texturePath.c_str());
        if (surface) {
            texture = SDL_CreateTextureFromSurface(context.renderer, surface);
            SDL_FreeSurface(surface);
            textureCache[sprite.texturePath] = texture;
        }
    } else {
        texture = it->second;
    }

    if (!texture) return;

    // Transform to screen space
    int screenX, screenY;
    context.worldToScreen(transform.x, transform.y, screenX, screenY);

    float screenWidth = context.worldToScreenScale(sprite.width);
    float screenHeight = context.worldToScreenScale(sprite.height);

    // Render sprite
    SDL_Rect destRect;
    destRect.x = screenX - static_cast<int>(screenWidth / 2);
    destRect.y = screenY - static_cast<int>(screenHeight / 2);
    destRect.w = static_cast<int>(screenWidth);
    destRect.h = static_cast<int>(screenHeight);

    SDL_SetTextureColorMod(texture,
        static_cast<Uint8>(sprite.r * 255),
        static_cast<Uint8>(sprite.g * 255),
        static_cast<Uint8>(sprite.b * 255));
    SDL_SetTextureAlphaMod(texture, static_cast<Uint8>(sprite.a * 255));

    SDL_RenderCopyEx(context.renderer, texture, nullptr, &destRect,
                     transform.rotation, nullptr, SDL_FLIP_NONE);
}
```

**4. Register the renderer:**
```cpp
// In Engine::core() or your game initialization:
componentManager.registerComponent<SpriteComponent>();

auto renderSystem = std::make_unique<SimpleRenderSystem>();
renderSystem->registerRenderHandler<ShapeRenderComponent>(
    std::make_unique<ShapeComponentRenderer>()
);
renderSystem->registerRenderHandler<SpriteComponent>(
    std::make_unique<SpriteComponentRenderer>()
);
systemManager.registerSystem(std::move(renderSystem));
```

### Creating a Custom System

Let's create a physics system:

```cpp
// src/engine/systems/physics_system.hpp
#pragma once
#include "../core/core_types.hpp"

static const int PHYSICS_SYSTEM_PRIORITY_MAJOR = 4;
static const int PHYSICS_SYSTEM_PRIORITY_MINOR = 0;

class PhysicsSystem : public ISystem
{
public:
    PhysicsSystem() : ISystem(PHYSICS_SYSTEM_PRIORITY_MAJOR,
                              PHYSICS_SYSTEM_PRIORITY_MINOR) {}
    ~PhysicsSystem() override = default;

    void init(Engine& engine) override;
    void update(Engine& engine, float deltaTime) override;

private:
    void applyGravity(Engine& engine, float deltaTime);
    void resolveCollisions(Engine& engine);
};
```

```cpp
// src/engine/systems/physics_system.cpp
#include "physics_system.hpp"
#include "../core/engine.hpp"

void PhysicsSystem::init(Engine& engine) {
    // Physics system initialization
}

void PhysicsSystem::update(Engine& engine, float deltaTime) {
    applyGravity(engine, deltaTime);
    resolveCollisions(engine);
}

void PhysicsSystem::applyGravity(Engine& engine, float deltaTime) {
    // Get all entities with physics components
    // Apply gravity, update velocities, etc.
}

void PhysicsSystem::resolveCollisions(Engine& engine) {
    // Check hitboxes, resolve collisions
}
```

**Register the system:**
```cpp
systemManager.registerSystem(std::make_unique<PhysicsSystem>());
```

---

## Performance Tips

### 1. Reserve Component Capacity
If you know roughly how many entities you'll have:
```cpp
// In ComponentArray constructor or during init
components.reserve(10000);
entityToIndex.reserve(10000);
indexToEntity.reserve(10000);
```

### 2. Batch Entity Creation
Create entities in batches to minimize allocations:
```cpp
std::vector<Entity> enemies;
enemies.reserve(100);
for (int i = 0; i < 100; i++) {
    enemies.push_back(engine.createEntity());
}
```

### 3. Swap Render Systems for Performance
```cpp
// Development: Flexible renderer
#ifdef DEBUG
    auto renderSystem = std::make_unique<SimpleRenderSystem>();
#else
    // Production: Optimized batch renderer
    auto renderSystem = std::make_unique<FastBatchRenderSystem>();
#endif
```

### 4. Use Entity Component Masks for Queries
The `ComponentManager` uses 64-bit masks for fast component checks:
```cpp
// This is very fast (single bitwise AND operation)
if (componentManager.hasComponent<TransformComponent>(entity)) {
    // ...
}
```

---

## Troubleshooting

### No entities rendering?
- Ensure you have an active camera with `active = true`
- Check that entities have both a renderable component AND `TransformComponent`
- Verify the renderer is registered for the component type

### Entities rendering in wrong order?
- Check Z-coordinates (higher Z = rendered on top)
- If using Y-sorting, ensure `engine.setYSorting(true)` is called
- Remember: Z-sorting is primary, Y-sorting is secondary

### Slow performance?
- Profile to identify bottlenecks
- Consider creating a specialized render system for your use case
- Implement frustum culling to skip off-screen entities
- Batch entities by material/texture to reduce state changes

---

## Further Reading

- **ECS Architecture**: Research Data-Oriented Design principles
- **SDL2 Documentation**: https://wiki.libsdl.org/
- **Emscripten**: https://emscripten.org/docs/

Happy game development with Seriously Engine!
