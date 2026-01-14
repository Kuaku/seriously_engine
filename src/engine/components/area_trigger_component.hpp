#pragma once
#include "shape_render_component.hpp"
#include "../core/core_types.hpp"
#include <set>

class AreaTriggerComponent
{
public:
    Shape shape = CIRCLE;
    float radius = 10.0f;
    float width = 10.0f;
    float height = 10.0f;
    uint64_t triggerMask = 0;

    // Track which entities are currently inside this trigger
    std::set<Entity, EntityCompare> entitiesInside;

    virtual void onEnter(Entity other) {}
    virtual void onExit(Entity other) {}
};
