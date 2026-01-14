#pragma once
#include "../core/core_types.hpp"

static const int COLLISION_SYSTEM_PRIORITY_MAJOR = 6;
static const int COLLISION_SYSTEM_PRIORITY_MINOR = 0;

class CollisionSystem : public ISystem
{
public:
    CollisionSystem() : ISystem(COLLISION_SYSTEM_PRIORITY_MAJOR, COLLISION_SYSTEM_PRIORITY_MINOR) {}
    ~CollisionSystem() override = default;

    void init(Engine& engine) override;
    void update(Engine& engine, float deltaTime) override;

private:
    // Check entity vs entity collisions
    void checkEntityVsEntity(Engine& engine);

    // Check entity vs tilemap collisions
    void checkEntityVsTilemap(Engine& engine);
};
