#pragma once
#include "../core/core_types.hpp"

static const int AREA_TRIGGER_SYSTEM_PRIORITY_MAJOR = 7;
static const int AREA_TRIGGER_SYSTEM_PRIORITY_MINOR = 0;

class AreaTriggerSystem : public ISystem
{
public:
    AreaTriggerSystem() : ISystem(AREA_TRIGGER_SYSTEM_PRIORITY_MAJOR, AREA_TRIGGER_SYSTEM_PRIORITY_MINOR) {}
    ~AreaTriggerSystem() override = default;

    void init(Engine& engine) override;
    void update(Engine& engine, float deltaTime) override;

private:
    // Check entity-based area triggers
    void checkAreaTriggerEntities(Engine& engine);

    // Check tilemap-based area triggers
    void checkTilemapTriggers(Engine& engine);
};
