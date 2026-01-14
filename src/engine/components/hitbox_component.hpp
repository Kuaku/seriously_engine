#pragma once
#include "shape_render_component.hpp"

class HitboxComponent
{
public:
    Shape shape = CIRCLE;
    float radius = 10.0f;
    float width = 10.0f;
    float height = 10.0f;
    uint64_t collisionMask = 0;
    virtual void onCollision(Entity other) {}
};
