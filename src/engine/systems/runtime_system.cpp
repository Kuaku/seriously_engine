#include "runtime_system.hpp"
#include "../core/engine.hpp"
#include "../ecs/component_array.hpp"

void RuntimeSystem::init(Engine& engine)
{
    ComponentArray<RuntimeComponent>* componentArray = engine.getComponentManager().getComponentArray<RuntimeComponent>();

    for (size_t i = 0; i < componentArray->size(); ++i) {
        Entity entity = componentArray->getEntityForComponent(static_cast<int>(i));
        RuntimeComponent& component = componentArray->getData(entity);
        if (component.onInit) {
            component.onInit(engine, entity);
        }
    }
}

void RuntimeSystem::update(Engine& engine, float deltaTime)
{
    ComponentArray<RuntimeComponent>* componentArray = engine.getComponentManager().getComponentArray<RuntimeComponent>();

    for (size_t i = 0; i < componentArray->size(); ++i) {
        Entity entity = componentArray->getEntityForComponent(static_cast<int>(i));
        RuntimeComponent& component = componentArray->getData(entity);
        if (component.onUpdate) {
            component.onUpdate(engine, entity, deltaTime);
        }
    }
}
