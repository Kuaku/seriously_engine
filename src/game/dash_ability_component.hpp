#pragma once

// Data component for dash ability
class DashAbilityComponent
{
public:
    float dashForce = 500.0f;
    float dashDuration = 0.1f;
    float cooldown = 1.0f;

    // State
    float cooldownTimer = 0.0f;
    float activeTimer = 0.0f;
    bool isActive = false;
};
