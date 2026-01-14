#include "engine.hpp"
#include "../renderer/shape_component_renderer.hpp"
#include "../renderer/tilemap_component_renderer.hpp"
#include "../systems/collision_system.hpp"
#include "../systems/area_trigger_system.hpp"
#include "../systems/physics_system.hpp"
#include <stdexcept>

void Engine::core()
{
    componentManager.registerComponent<TransformComponent>();
    componentManager.registerComponent<ShapeRenderComponent>();
    componentManager.registerComponent<RuntimeComponent>();
    componentManager.registerComponent<Camera2DComponent>();
    componentManager.registerComponent<HitboxComponent>();
    componentManager.registerComponent<AreaTriggerComponent>();
    componentManager.registerComponent<TileMapComponent>();
    componentManager.registerComponent<VelocityComponent>();
    systemManager.registerSystem(std::make_unique<RuntimeSystem>());
    systemManager.registerSystem(std::make_unique<PhysicsSystem>());

    // Create and configure render system
    auto renderSystem = std::make_unique<SimpleRenderSystem>();
    renderSystem->registerRenderHandler<ShapeRenderComponent>(std::make_unique<ShapeComponentRenderer>());
    renderSystem->registerRenderHandler<TileMapComponent>(std::make_unique<TileMapComponentRenderer>());
    systemManager.registerSystem(std::move(renderSystem));
    systemManager.registerSystem(std::make_unique<CollisionSystem>());
    systemManager.registerSystem(std::make_unique<AreaTriggerSystem>());
}

void Engine::initialize(int width, int height, const char* title)
{
    screenWidth = width;
    screenHeight = height;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        throw std::runtime_error("Engine::initialize - Failed to initialize SDL");
    }
    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        screenWidth, screenHeight,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        throw std::runtime_error("Engine::initialize - Failed to create SDL window");
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (!renderer) {
        throw std::runtime_error("Engine::initialize - Failed to create SDL renderer");
    }

    systemManager.initSystems(*this);
    lastTime = SDL_GetTicks();
}

void Engine::run()
{
    emscripten_set_main_loop_arg(
        [](void* arg) {
            Engine* engine = static_cast<Engine*>(arg);
            engine->onRun();
        },
        this,
        0,
        1
    );
}

void Engine::onRun()
{
    const float targetFrameTime = 1.0f / 60.0f;

    // Handle events
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            emscripten_cancel_main_loop();
            return;
        }
    }

    // Calculate delta time
    Uint32 currentTime = SDL_GetTicks();
    float deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;
    accumulator += deltaTime;

    // Fixed timestep update
    while (accumulator >= targetFrameTime) {
        systemManager.updateSystems(*this, targetFrameTime);
        accumulator -= targetFrameTime;
    }

    // Clear screen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Render
    systemManager.renderSystems(*this);

    // Present
    SDL_RenderPresent(renderer);
}

Engine::~Engine()
{
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}
