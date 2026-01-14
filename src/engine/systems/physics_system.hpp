#pragma once
#include "../core/core_types.hpp"

static const int PHYSICS_SYSTEM_PRIORITY_MAJOR = 5;
static const int PHYSICS_SYSTEM_PRIORITY_MINOR = 5; // After RuntimeSystem, before CollisionSystem

class PhysicsSystem : public ISystem
{
public:
    PhysicsSystem() : ISystem(PHYSICS_SYSTEM_PRIORITY_MAJOR, PHYSICS_SYSTEM_PRIORITY_MINOR) {}
    ~PhysicsSystem() override = default;

    void init(Engine& engine) override;
    void update(Engine& engine, float deltaTime) override;
};
