#pragma once
#include <cmath>

class VelocityComponent
{
public:
    // Movement velocity (clamped to maxSpeed)
    float vx = 0.0f;
    float vy = 0.0f;

    // Force velocity (dash, knockback, etc - not clamped)
    float forceVx = 0.0f;
    float forceVy = 0.0f;

    float maxSpeed = 0.0f; // Maximum speed for movement (0 = unlimited)

    // Get total velocity (movement + force)
    float getTotalVx() const { return vx + forceVx; }
    float getTotalVy() const { return vy + forceVy; }
};
