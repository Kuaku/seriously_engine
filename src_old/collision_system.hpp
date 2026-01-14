#pragma once
#include <SDL2/SDL.h>
#include "basic_types.hpp"
#include <algorithm>
#include "collision_types.hpp"
#include "entity.hpp"
#include "tile_map.hpp"

namespace Collision {
    // Circle vs Circle
    inline bool circleVsCircle(Vector2 pos1, float radius1, Vector2 pos2, float radius2) {
        float dx = pos2.x - pos1.x;
        float dy = pos2.y - pos1.y;
        float distSq = dx * dx + dy * dy;
        float radiusSum = radius1 + radius2;
        return distSq <= (radiusSum * radiusSum);
    }
    
    // Circle vs Rectangle
    inline bool circleVsRect(Vector2 circlePos, float radius, SDL_Rect rect) {
        // Find closest point on rectangle to circle center
        float closestX = std::max(static_cast<float>(rect.x), 
                                   std::min(circlePos.x, static_cast<float>(rect.x + rect.w)));
        float closestY = std::max(static_cast<float>(rect.y), 
                                   std::min(circlePos.y, static_cast<float>(rect.y + rect.h)));
        
        // Calculate distance
        float dx = circlePos.x - closestX;
        float dy = circlePos.y - closestY;
        float distSq = dx * dx + dy * dy;
        
        return distSq <= (radius * radius);
    }
    
    // Get push-out vector for circle-rect collision
    inline Vector2 getCircleRectPushout(Vector2 circlePos, float radius, SDL_Rect rect) {
        float closestX = std::max(static_cast<float>(rect.x), 
                                   std::min(circlePos.x, static_cast<float>(rect.x + rect.w)));
        float closestY = std::max(static_cast<float>(rect.y), 
                                   std::min(circlePos.y, static_cast<float>(rect.y + rect.h)));
        
        Vector2 toCircle = circlePos - Vector2(closestX, closestY);
        float dist = toCircle.length();
        
        if (dist == 0) {
            // Circle center is inside rect, push in direction of nearest edge
            float leftDist = circlePos.x - rect.x;
            float rightDist = (rect.x + rect.w) - circlePos.x;
            float topDist = circlePos.y - rect.y;
            float bottomDist = (rect.y + rect.h) - circlePos.y;
            
            float minDist = std::min({leftDist, rightDist, topDist, bottomDist});
            
            if (minDist == leftDist) return Vector2(-radius - leftDist, 0);
            if (minDist == rightDist) return Vector2(radius + rightDist, 0);
            if (minDist == topDist) return Vector2(0, -radius - topDist);
            return Vector2(0, radius + bottomDist);
        }
        
        float overlap = radius - dist;
        return toCircle.normalized() * overlap;
    }
    
    // Raycast against circle
    struct RayHit {
        bool hit;
        Vector2 point;
        float distance;
        Entity* entity;
        
        RayHit() : hit(false), distance(INFINITY), entity(nullptr) {}
    };
    
    inline RayHit rayVsCircle(Vector2 rayStart, Vector2 rayDir, float maxDist, 
                              Vector2 circlePos, float radius) {
        RayHit result;
        
        Vector2 toCircle = circlePos - rayStart;
        float projection = toCircle.dot(rayDir);
        
        if (projection < 0) return result;  // Circle is behind ray
        
        Vector2 closestPoint = rayStart + rayDir * projection;
        float distToCenter = (closestPoint - circlePos).length();
        
        if (distToCenter > radius) return result;  // Ray misses circle
        
        // Calculate intersection distance
        float halfChord = std::sqrt(radius * radius - distToCenter * distToCenter);
        float hitDist = projection - halfChord;
        
        if (hitDist < 0 || hitDist > maxDist) return result;
        
        result.hit = true;
        result.distance = hitDist;
        result.point = rayStart + rayDir * hitDist;
        return result;
    }
}

class CollisionSystem {
    private:
        TileMap* tileMap;
        std::vector<Entity*> entities;
    public:
        CollisionSystem(TileMap* map) : tileMap(map) {}
    
    void addEntity(Entity* entity) {
        entities.push_back(entity);
    }
    
    void removeEntity(Entity* entity) {
        entities.erase(
            std::remove(entities.begin(), entities.end(), entity),
            entities.end()
        );
    }
    
    // Handle entity vs tile collision with sliding
    bool resolveEntityVsTiles(Entity* entity) {
        Vector2 pos = entity->getPosition();
        float radius = entity->getRadius();
        
        // Get nearby wall tiles
        auto walls = tileMap->getTilesAroundPoint(pos, radius);
        
        Vector2 totalPushout(0, 0);
        
        for (const auto& wall : walls) {
            if (Collision::circleVsRect(pos, radius, wall)) {
                Vector2 pushout = Collision::getCircleRectPushout(pos, radius, wall);
                totalPushout = totalPushout + pushout;
            }
        }
        
        if (totalPushout.length() > 0) {
            entity->setPosition(pos + totalPushout);
        }

        return totalPushout.length() > 0;
    }
    
    // Handle entity vs entity collisions
    void checkEntityCollisions() {
        for (size_t i = 0; i < entities.size(); i++) {
            if (!entities[i]->isActive()) continue;
            
            for (size_t j = i + 1; j < entities.size(); j++) {
                if (!entities[j]->isActive()) continue;
                
                // Check if these entities should collide
                if (!entities[i]->shouldCollideWith(entities[j]->getLayer()) &&
                    !entities[j]->shouldCollideWith(entities[i]->getLayer())) {
                    continue;
                }
                
                // Circle vs circle collision
                if (Collision::circleVsCircle(
                    entities[i]->getPosition(), entities[i]->getRadius(),
                    entities[j]->getPosition(), entities[j]->getRadius())) {
                    
                    entities[i]->onCollision(entities[j]);
                    entities[j]->onCollision(entities[i]);
                }
            }
        }
    }
    
    // Raycast to find first hit entity
    Collision::RayHit raycast(Vector2 start, Vector2 direction, float maxDistance, 
                              CollisionLayer layerMask) {
        Collision::RayHit closestHit;
        Vector2 normalizedDir = direction.normalized();
        
        for (Entity* entity : entities) {
            if (!entity->isActive()) continue;
            if (!hasLayer(layerMask, entity->getLayer())) continue;
            
            Collision::RayHit hit = Collision::rayVsCircle(
                start, normalizedDir, maxDistance,
                entity->getPosition(), entity->getRadius()
            );
            
            if (hit.hit && hit.distance < closestHit.distance) {
                closestHit = hit;
                closestHit.entity = entity;
            }
        }
        
        return closestHit;
    }
    
    // Get all entities in radius (for explosion damage)
    std::vector<Entity*> getEntitiesInRadius(Vector2 center, float radius, 
                                             CollisionLayer layerMask) {
        std::vector<Entity*> result;
        
        for (Entity* entity : entities) {
            if (!entity->isActive()) continue;
            if (!hasLayer(layerMask, entity->getLayer())) continue;
            
            if (Collision::circleVsCircle(center, radius, 
                entity->getPosition(), entity->getRadius())) {
                result.push_back(entity);
            }
        }
        
        return result;
    }
    
    void update() {
        // First check entity-entity collisions
        checkEntityCollisions();
        
        // Then resolve all tile collisions (so entities don't go through walls)
        for (Entity* entity : entities) {
            if (entity->isActive()) {
                bool hitWall = resolveEntityVsTiles(entity);
                if (hitWall) {
                    entity->onWallCollision();
                }
            }
        }
    }
    
    void clearInactiveEntities() {
        entities.erase(
            std::remove_if(entities.begin(), entities.end(),
                [](Entity* e) { return !e->isActive(); }),
            entities.end()
        );
    }
};