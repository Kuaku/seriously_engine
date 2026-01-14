#pragma once
#include "../engine/seriously.hpp"

class CameraControllerComponent
{
public:
    float followSpeed = 5.0f; // Speed at which the camera follows the target
    Entity target = Entity{0, 0}; // Entity to follow
};

inline RuntimeComponent createCameraController()
{
    RuntimeComponent controller;

    controller.onUpdate = [](Engine& engine, Entity entity, float deltaTime) {
        CameraControllerComponent& camController = engine.getComponent<CameraControllerComponent>(entity);
        TransformComponent& camTransform = engine.getComponent<TransformComponent>(entity);

        if (camController.target.first == 0 && camController.target.second == 0) {
            return; // No target to follow
        }

        TransformComponent& targetTransform = engine.getComponent<TransformComponent>(camController.target);

        // Smoothly interpolate camera position towards target position
        camTransform.x += (targetTransform.x - camTransform.x) * camController.followSpeed * deltaTime;
        camTransform.y += (targetTransform.y - camTransform.y) * camController.followSpeed * deltaTime;
    };

    return controller;
}