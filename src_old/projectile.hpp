#pragma once
#include "entity.hpp"
#include "collision_system.hpp"
#include <SDL2/SDL.h>
#include <iostream>

class Projectile : public Entity {
private:
    float lifetime;
    float maxLifetime = 2.0f;
    float explosionRadius = 60.0f;
    CollisionSystem* collisionSystem;

public:
    Projectile(Vector2 pos, Vector2 direction, float speed, CollisionSystem* colSys)
        : Entity(pos.x, pos.y, 8.0f, CollisionLayer::PROJECTILE),
          lifetime(0), collisionSystem(colSys) {
        velocity = direction.normalized() * speed;
        setCollidesWith(CollisionLayer::WALL | CollisionLayer::ENEMY);
    }

    void update(float deltaTime) override {
        lifetime += deltaTime;

        if (lifetime >= maxLifetime) {
            setActive(false);
            return;
        }

        position = position + velocity * deltaTime;
    }

    void explode() {
        auto hitEntities = collisionSystem->getEntitiesInRadius(
            position, explosionRadius, CollisionLayer::ENEMY
        );

        for (Entity* entity : hitEntities) {
            entity->setActive(false);
        }
    }

    void render(SDL_Renderer* renderer, Vector2 cameraOffset) override {
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);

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
        if (other->getLayer() == CollisionLayer::ENEMY ||
            other->getLayer() == CollisionLayer::WALL) {
            explode();
            setActive(false);
        }
    }

    void onWallCollision() override {
        explode();
        setActive(false);
    }
};
