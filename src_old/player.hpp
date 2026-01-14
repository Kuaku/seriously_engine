#pragma once
#include "entity.hpp"
#include "spells.hpp"
#include <SDL2/SDL.h>
#include <memory>
#include <cmath>

class Player : public Entity {
private:
    float maxSpeed = 300.0f;
    float acceleration = 1500.0f;
    float friction = 10.0f;
    bool isDashing = false;
    Vector2 movement_velocity = Vector2(0, 0);
    Vector2 last_move_dir = Vector2(1, 0);

    std::unique_ptr<DashSpell> dashSpell;
    std::unique_ptr<FireballSpell> fireballSpell;

public:
    Player(float x, float y, CollisionSystem* collisionSystem);

    void addUserInput(const Vector2& dir, float deltaTime) {
        if (isDashing) return;

        if (dir.length() > 0) {
            last_move_dir = dir.normalized();
        }

        movement_velocity = movement_velocity + dir * (acceleration * deltaTime);
        if (movement_velocity.length() > maxSpeed) {
            movement_velocity = movement_velocity.normalized() * maxSpeed;
        }
    }

    void dash();
    void castFireball();

    void addForce(Vector2 force, float deltaTime) {
        velocity = velocity + force;
    }

    void update(float deltaTime) override;

    void render(SDL_Renderer* renderer, Vector2 cameraOffset) override {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

        int screenX = static_cast<int>(position.x - cameraOffset.x);
        int screenY = static_cast<int>(position.y - cameraOffset.y);

        for (int y = -radius; y <= radius; y++) {
            for (int x = -radius; x <= radius; x++) {
                if (x * x + y * y <= radius * radius) {
                    SDL_RenderDrawPoint(renderer, screenX + x, screenY + y);
                }
            }
        }
    }

    void onCollision(Entity* other) override {
        if (other->getLayer() == CollisionLayer::ENEMY) {
            std::cout << "Player hit by enemy!" << std::endl;
        }
    }

    void setIsDashing(bool dash) {
        isDashing = dash;
    }

    Vector2 getLastMoveDir() const {
        return last_move_dir;
    }
};
