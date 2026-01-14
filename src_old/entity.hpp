#pragma once
#include "basic_types.hpp"
#include "collision_types.hpp"
#include <SDL2/SDL.h>

class Entity {
    protected:
        Vector2 position;
        Vector2 velocity;
        float radius;
        bool active;
        CollisionLayer layer;
        CollisionLayer collidesWith;
    public:
        Entity(float x, float y, float radius, CollisionLayer layer) : 
            position(x, y), 
            velocity(0.0f, 0.0f), 
            radius(radius), 
            active(true), 
            layer(layer), 
            collidesWith(static_cast<CollisionLayer>(0)) 
        {}

        virtual ~Entity() = default;

        Vector2 getPosition() const { return position;}
        Vector2 getVelocity() const { return velocity; }
        float getRadius() const { return radius; }
        bool isActive() const { return active; }
        CollisionLayer getLayer() const { return layer; }

        void setPosition(const Vector2& pos) { position = pos; }
        void setVelocity(const Vector2& vel) { velocity = vel; }
        void setActive(bool isActive) { active = isActive; }
        void setCollidesWith(CollisionLayer layers) { collidesWith = layers; }

        bool shouldCollideWith(CollisionLayer otherLayer) const {
            return hasLayer(collidesWith, otherLayer);
        }

        virtual void update(float deltaTime) {
            position = position + velocity * deltaTime;
        }

        virtual void onCollision(Entity* other) {}
        virtual void onWallCollision() {}

        virtual void render(SDL_Renderer* renderer, Vector2 cameraOffset) {
            // Default: render as circle
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            int screenX = static_cast<int>(position.x - cameraOffset.x);
            int screenY = static_cast<int>(position.y - cameraOffset.y);
            
            // Draw circle as multiple points (simple approximation)
            for (int i = 0; i < 360; i += 10) {
                float angle = i * M_PI / 180.0f;
                int px = screenX + static_cast<int>(radius * cos(angle));
                int py = screenY + static_cast<int>(radius * sin(angle));
                SDL_RenderDrawPoint(renderer, px, py);
            }
        }
};