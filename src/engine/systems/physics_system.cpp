#include "physics_system.hpp"
#include "../core/engine.hpp"
#include "../ecs/component_array.hpp"

void PhysicsSystem::init(Engine& engine)
{
    // Physics system initialization
}

void PhysicsSystem::update(Engine& engine, float deltaTime)
{
    ComponentManager& cm = engine.getComponentManager();

    ComponentArray<VelocityComponent>* velocityArray = cm.getComponentArray<VelocityComponent>();

    // Apply velocity to all entities with VelocityComponent and TransformComponent
    for (size_t i = 0; i < velocityArray->size(); ++i) {
        Entity entity = velocityArray->getEntityForComponent(static_cast<int>(i));

        if (!cm.hasComponent<TransformComponent>(entity)) {
            continue;
        }

        VelocityComponent& velocity = velocityArray->getData(entity);
        TransformComponent& transform = cm.getComponent<TransformComponent>(entity);

        // Apply total velocity (movement + force)
        transform.x += velocity.getTotalVx() * deltaTime;
        transform.y += velocity.getTotalVy() * deltaTime;
    }
}
