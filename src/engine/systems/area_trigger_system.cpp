#include "area_trigger_system.hpp"
#include "../core/engine.hpp"
#include "../ecs/component_array.hpp"
#include "../utils/collision_utils.hpp"
#include <set>
#include <algorithm>

void AreaTriggerSystem::init(Engine& engine)
{
    // Area trigger system initialization (if needed)
}

void AreaTriggerSystem::update(Engine& engine, float deltaTime)
{
    // Check entity-based area triggers
    checkAreaTriggerEntities(engine);

    // Check tilemap-based area triggers
    checkTilemapTriggers(engine);
}

void AreaTriggerSystem::checkAreaTriggerEntities(Engine& engine)
{
    ComponentManager& cm = engine.getComponentManager();

    ComponentArray<AreaTriggerComponent>* triggerArray = cm.getComponentArray<AreaTriggerComponent>();
    ComponentArray<HitboxComponent>* hitboxArray = cm.getComponentArray<HitboxComponent>();

    // For each trigger entity
    for (size_t i = 0; i < triggerArray->size(); ++i) {
        Entity triggerEntity = triggerArray->getEntityForComponent(static_cast<int>(i));

        if (!cm.hasComponent<TransformComponent>(triggerEntity)) {
            continue;
        }

        AreaTriggerComponent& trigger = triggerArray->getData(triggerEntity);
        TransformComponent& triggerTransform = cm.getComponent<TransformComponent>(triggerEntity);

        // Track current overlaps
        std::set<Entity, EntityCompare> currentOverlaps;

        // Check each entity with hitbox
        for (size_t j = 0; j < hitboxArray->size(); ++j) {
            Entity entity = hitboxArray->getEntityForComponent(static_cast<int>(j));

            // Skip if same entity or no transform
            if (entity == triggerEntity || !cm.hasComponent<TransformComponent>(entity)) {
                continue;
            }

            HitboxComponent& hitbox = hitboxArray->getData(entity);

            // Check trigger mask
            if ((trigger.triggerMask & hitbox.collisionMask) == 0) {
                continue;
            }

            TransformComponent& transform = cm.getComponent<TransformComponent>(entity);

            // Check if entity overlaps with trigger
            bool overlaps = CollisionUtils::checkShapeCollision(
                trigger.shape, triggerTransform.x, triggerTransform.y,
                trigger.radius, trigger.width, trigger.height,
                hitbox.shape, transform.x, transform.y,
                hitbox.radius, hitbox.width, hitbox.height
            );

            if (overlaps) {
                currentOverlaps.insert(entity);
            }
        }

        // Compare with previous state to detect enter/exit events

        // Check for new entities (entered)
        for (const Entity& entity : currentOverlaps) {
            if (trigger.entitiesInside.find(entity) == trigger.entitiesInside.end()) {
                // Entity just entered
                trigger.onEnter(entity);
            }
        }

        // Check for entities that left (exited)
        for (const Entity& entity : trigger.entitiesInside) {
            if (currentOverlaps.find(entity) == currentOverlaps.end()) {
                // Entity just exited
                trigger.onExit(entity);
            }
        }

        // Update state
        trigger.entitiesInside = currentOverlaps;
    }
}

void AreaTriggerSystem::checkTilemapTriggers(Engine& engine)
{
    ComponentManager& cm = engine.getComponentManager();

    ComponentArray<TileMapComponent>* tilemapArray = cm.getComponentArray<TileMapComponent>();
    ComponentArray<HitboxComponent>* hitboxArray = cm.getComponentArray<HitboxComponent>();

    // For each tilemap
    for (size_t tmIdx = 0; tmIdx < tilemapArray->size(); ++tmIdx) {
        Entity tilemapEntity = tilemapArray->getEntityForComponent(static_cast<int>(tmIdx));
        TileMapComponent& tilemap = tilemapArray->getData(tilemapEntity);

        // Get tilemap transform (offset)
        float tilemapOffsetX = 0.0f;
        float tilemapOffsetY = 0.0f;
        if (cm.hasComponent<TransformComponent>(tilemapEntity)) {
            TransformComponent& tilemapTransform = cm.getComponent<TransformComponent>(tilemapEntity);
            tilemapOffsetX = tilemapTransform.x;
            tilemapOffsetY = tilemapTransform.y;
        }

        // Build a map of current tile overlaps for all tiles
        std::unordered_map<int, std::set<Entity, EntityCompare>> currentTileOverlaps;

        // Check each entity with hitbox
        for (size_t i = 0; i < hitboxArray->size(); ++i) {
            Entity entity = hitboxArray->getEntityForComponent(static_cast<int>(i));

            if (!cm.hasComponent<TransformComponent>(entity)) {
                continue;
            }

            HitboxComponent& hitbox = hitboxArray->getData(entity);
            TransformComponent& transform = cm.getComponent<TransformComponent>(entity);

            // Calculate entity bounds for tile range checking
            float entityRadius = (hitbox.shape == CIRCLE) ? hitbox.radius :
                                 std::max(hitbox.width, hitbox.height) * 0.5f;

            // Convert to grid coordinates
            int minGridX, minGridY, maxGridX, maxGridY;
            tilemap.worldToGrid(transform.x - entityRadius - tilemapOffsetX,
                              transform.y - entityRadius - tilemapOffsetY,
                              minGridX, minGridY);
            tilemap.worldToGrid(transform.x + entityRadius - tilemapOffsetX,
                              transform.y + entityRadius - tilemapOffsetY,
                              maxGridX, maxGridY);

            // Check nearby tiles
            for (int gy = minGridY; gy <= maxGridY; ++gy) {
                for (int gx = minGridX; gx <= maxGridX; ++gx) {
                    if (!tilemap.isValidGridPosition(gx, gy)) {
                        continue;
                    }

                    uint8_t tileID = tilemap.getTile(gx, gy);
                    if (tileID == 0) {
                        continue; // Empty tile
                    }

                    // Get tile properties
                    auto it = tilemap.tileProperties.find(tileID);
                    if (it == tilemap.tileProperties.end()) {
                        continue;
                    }

                    const TileProperties& props = it->second;

                    // Skip if not a trigger
                    if (!props.isTrigger) {
                        continue;
                    }

                    // Check trigger mask
                    if ((props.triggerMask & hitbox.collisionMask) == 0) {
                        continue;
                    }

                    // Get tile world position
                    float tileWorldX, tileWorldY;
                    tilemap.gridToWorld(gx, gy, tileWorldX, tileWorldY);
                    tileWorldX += tilemapOffsetX;
                    tileWorldY += tilemapOffsetY;

                    // Check overlap (tiles are always rectangles)
                    bool overlaps = CollisionUtils::checkShapeCollision(
                        hitbox.shape, transform.x, transform.y,
                        hitbox.radius, hitbox.width, hitbox.height,
                        RECTANGLE, tileWorldX, tileWorldY,
                        0.0f, static_cast<float>(tilemap.tileSize),
                        static_cast<float>(tilemap.tileSize)
                    );

                    if (overlaps) {
                        int tileIndex = tilemap.gridToIndex(gx, gy);
                        currentTileOverlaps[tileIndex].insert(entity);

                        // Check if this is a new overlap (enter event)
                        auto& previousOverlaps = tilemap.tilesWithEntities[tileIndex];
                        if (previousOverlaps.find(entity) == previousOverlaps.end()) {
                            // Entity just entered this tile
                            if (props.onEnter) {
                                props.onEnter(entity);
                            }
                        }
                    }
                }
            }
        }

        // Check for exit events (entities that were in tiles but are no longer)
        for (auto& pair : tilemap.tilesWithEntities) {
            int tileIndex = pair.first;
            std::set<Entity, EntityCompare>& previousOverlaps = pair.second;

            // Get current overlaps for this tile
            std::set<Entity, EntityCompare>& currentOverlaps = currentTileOverlaps[tileIndex];

            // Get tile properties for exit callback
            int gx = tileIndex % tilemap.gridWidth;
            int gy = tileIndex / tilemap.gridWidth;
            uint8_t tileID = tilemap.getTile(gx, gy);

            if (tileID != 0) {
                auto it = tilemap.tileProperties.find(tileID);
                if (it != tilemap.tileProperties.end()) {
                    const TileProperties& props = it->second;

                    // Check for entities that left
                    for (const Entity& entity : previousOverlaps) {
                        if (currentOverlaps.find(entity) == currentOverlaps.end()) {
                            // Entity just exited this tile
                            if (props.onExit) {
                                props.onExit(entity);
                            }
                        }
                    }
                }
            }
        }

        // Update state
        tilemap.tilesWithEntities = currentTileOverlaps;
    }
}
