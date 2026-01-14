#include "system_manager.hpp"
#include "../core/engine.hpp"

void SystemManager::registerSystem(std::unique_ptr<ISystem> system)
{
    int major = system->getPriority().major;
    if (major >= static_cast<int>(systems.size())) {
        systems.resize(major + 1);
    }
    
    auto& systemList = systems[major];
    auto it = systemList.begin();
    while (it != systemList.end() &&
           (*it)->getPriority().minor <= system->getPriority().minor) {
        ++it;
    }
    systemList.insert(it, std::move(system));
}

void SystemManager::initSystems(Engine& engine)
{
    for (auto& systemList : systems) {
        for (auto& system : systemList) {
            system->init(engine);
        }
    }
}

void SystemManager::updateSystems(Engine& engine, float deltaTime)
{
    for (auto& systemList : systems) {
        for (auto& system : systemList) {
            system->update(engine, deltaTime);
        }
    }
}

void SystemManager::renderSystems(Engine& engine)
{
    for (auto& systemList : systems) {
        for (auto& system : systemList) {
            system->render(engine);
        }
    }
}