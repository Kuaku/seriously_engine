#pragma once

// Data component for player movement physics
class PlayerMovementComponent
{
public:
    float maxSpeed = 300.0f;
    float acceleration = 1500.0f;
    float friction = 10.0f;

    // Track last movement direction for dash
    float lastDirX = 1.0f;
    float lastDirY = 0.0f;
};
