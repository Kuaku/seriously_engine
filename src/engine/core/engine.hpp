#pragma once
#include <SDL2/SDL.h>
#include <emscripten.h>

#include "../ecs/entity_manager.hpp"
#include "../ecs/component_manager.hpp"
#include "../ecs/system_manager.hpp"
#include "../systems/runtime_system.hpp"
#include "../systems/simple_render_system.hpp"


class Engine
{
public:
    Engine() = default;
    ~Engine();

    void core();
    void initialize(int width, int height, const char* title = "Seriously Engine");
    void run();
    void onRun();
    Entity createEntity();
    void destroyEntity(Entity entity);
    template<typename T>
    int registerComponent() { return componentManager.registerComponent<T>(); };
    template<typename T>
    void addComponent(Entity entity, const T& component) { componentManager.addComponent<T>(entity, component); };
    template<typename T>
    T& getComponent(Entity entity) { return componentManager.getComponent<T>(entity); };
    EntityManager& getEntityManager() { return entityManager; }
    ComponentManager& getComponentManager() { return componentManager; }
    SystemManager& getSystemManager() { return systemManager; }
    SDL_Renderer* getRenderer() { return renderer; }
    int getScreenWidth() const { return screenWidth; }
    int getScreenHeight() const { return screenHeight; }
    void setYSorting(bool enabled) { ySorting = enabled; }
    bool getYSorting() const { return ySorting; }
private:
    EntityManager entityManager;
    ComponentManager componentManager;    
    SystemManager systemManager;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int screenWidth = 800;
    int screenHeight = 600;
    Uint32 lastTime = 0;
    float accumulator = 0.0f;
    bool ySorting = false;
};

inline Entity Engine::createEntity()
{
    return entityManager.createEntity();
}

inline void Engine::destroyEntity(Entity entity)
{
    componentManager.removeEntity(entity);
    entityManager.destroyEntity(entity);
}