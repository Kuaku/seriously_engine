#pragma once
#include "entity.hpp"
#include <SDL2/SDL.h>
#include <iostream>

class Player;

class Enemy : public Entity {
private:
    Player* target;
    float moveSpeed = 100.0f;

public:
    Enemy(float x, float y, Player* player)
        : Entity(x, y, 20.0f, CollisionLayer::ENEMY), target(player) {
        setCollidesWith(CollisionLayer::WALL | CollisionLayer::PLAYER | CollisionLayer::PROJECTILE);
    }

    void update(float deltaTime) override {
        if (target && target->isActive()) {
            Vector2 toPlayer = target->getPosition() - position;
            float dist = toPlayer.length();

            if (dist > 50.0f) {
                velocity = toPlayer.normalized() * moveSpeed;
            } else {
                velocity = Vector2(0, 0);
            }
        }

        position = position + velocity * deltaTime;
    }

    void render(SDL_Renderer* renderer, Vector2 cameraOffset) override {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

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
        if (other->getLayer() == CollisionLayer::PROJECTILE) {
            setActive(false);
        }
    }
};
