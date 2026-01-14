#pragma once
#include "../engine/seriously.hpp"
#include "player_movement_component.hpp"
#include "dash_ability_component.hpp"
#include <SDL2/SDL.h>
#include <cmath>
#include <cstdio>

// Helper function to create a player controller runtime component
inline RuntimeComponent createPlayerController()
{
    RuntimeComponent controller;

    controller.onUpdate = [](Engine& engine, Entity entity, float deltaTime) {
        // Check if entity has required components
        if (!engine.getComponentManager().hasComponent<PlayerMovementComponent>(entity) ||
            !engine.getComponentManager().hasComponent<VelocityComponent>(entity)) {
            return;
        }

        PlayerMovementComponent& movement = engine.getComponent<PlayerMovementComponent>(entity);
        VelocityComponent& velocity = engine.getComponent<VelocityComponent>(entity);

        // Check if dash is active
        bool isDashing = false;
        if (engine.getComponentManager().hasComponent<DashAbilityComponent>(entity)) {
            DashAbilityComponent& dash = engine.getComponent<DashAbilityComponent>(entity);
            isDashing = dash.isActive;

            // Update dash cooldown
            if (dash.cooldownTimer > 0.0f) {
                dash.cooldownTimer -= deltaTime;
            }

            // Update active dash
            if (dash.isActive) {
                dash.activeTimer -= deltaTime;
                if (dash.activeTimer <= 0.0f) {
                    dash.isActive = false;
                }
            }

            // Handle dash input (Left Shift)
            const Uint8* keyState = SDL_GetKeyboardState(nullptr);
            if (keyState[SDL_SCANCODE_LSHIFT] && dash.cooldownTimer <= 0.0f && !dash.isActive) {
                // Activate dash
                dash.isActive = true;
                dash.activeTimer = dash.dashDuration;
                dash.cooldownTimer = dash.cooldown;

                // Apply dash force to force velocity (not movement velocity)
                velocity.forceVx = movement.lastDirX * dash.dashForce;
                velocity.forceVy = movement.lastDirY * dash.dashForce;

                printf("DASH ACTIVATED! Force: %f, Force Velocity: (%f, %f)\n",
                       dash.dashForce, velocity.forceVx, velocity.forceVy);
            }

            // Debug: print velocity during dash
            if (dash.isActive) {
                float totalSpeed = std::sqrt(velocity.getTotalVx() * velocity.getTotalVx() +
                                            velocity.getTotalVy() * velocity.getTotalVy());
                printf("Dashing... Force: (%f, %f), Movement: (%f, %f), Total Speed: %f\n",
                       velocity.forceVx, velocity.forceVy,
                       velocity.vx, velocity.vy,
                       totalSpeed);
            }
        }

        // During dash, only apply friction to force velocity and skip normal movement
        if (isDashing) {
            // Apply friction to force velocity (dash decays naturally)
            velocity.forceVx *= std::pow(1.0f / 5.0f, deltaTime);
            velocity.forceVy *= std::pow(1.0f / 5.0f, deltaTime);
            return;
        }

        // Always apply friction to force velocity (for knockback, etc)
        velocity.forceVx *= std::pow(1.0f / 5.0f, deltaTime);
        velocity.forceVy *= std::pow(1.0f / 5.0f, deltaTime);

        // Get keyboard state
        const Uint8* keyState = SDL_GetKeyboardState(nullptr);

        // Calculate input direction
        float inputX = 0.0f;
        float inputY = 0.0f;

        if (keyState[SDL_SCANCODE_W]) inputY += 1.0f;  // Up
        if (keyState[SDL_SCANCODE_S]) inputY -= 1.0f;  // Down
        if (keyState[SDL_SCANCODE_A]) inputX -= 1.0f;  // Left
        if (keyState[SDL_SCANCODE_D]) inputX += 1.0f;  // Right

        // Normalize diagonal movement
        if (inputX != 0.0f || inputY != 0.0f) {
            float length = std::sqrt(inputX * inputX + inputY * inputY);
            inputX /= length;
            inputY /= length;

            // Update last movement direction
            movement.lastDirX = inputX;
            movement.lastDirY = inputY;
        }

        // Apply acceleration
        velocity.vx += inputX * movement.acceleration * deltaTime;
        velocity.vy += inputY * movement.acceleration * deltaTime;

        // Apply friction
        velocity.vx *= std::pow(1.0f / movement.friction, deltaTime);
        velocity.vy *= std::pow(1.0f / movement.friction, deltaTime);

        // Clamp to max speed (only when not dashing)
        float speed = std::sqrt(velocity.vx * velocity.vx + velocity.vy * velocity.vy);
        if (speed > movement.maxSpeed) {
            float scale = movement.maxSpeed / speed;
            velocity.vx *= scale;
            velocity.vy *= scale;
        }
    };

    return controller;
}
