#include "collision_system.hpp"
#include "../core/engine.hpp"
#include "../ecs/component_array.hpp"
#include "../utils/collision_utils.hpp"

void CollisionSystem::init(Engine& engine)
{
    // Collision system initialization (if needed)
}

void CollisionSystem::update(Engine& engine, float deltaTime)
{
    // Check entity vs entity collisions
    checkEntityVsEntity(engine);

    // Check entity vs tilemap collisions
    checkEntityVsTilemap(engine);
}

void CollisionSystem::checkEntityVsEntity(Engine& engine)
{
    ComponentManager& cm = engine.getComponentManager();

    ComponentArray<HitboxComponent>* hitboxArray = cm.getComponentArray<HitboxComponent>();
    ComponentArray<TransformComponent>* transformArray = cm.getComponentArray<TransformComponent>();

    // Check all pairs of entities with hitboxes
    for (size_t i = 0; i < hitboxArray->size(); ++i) {
        Entity entityA = hitboxArray->getEntityForComponent(static_cast<int>(i));

        // Entity must have both hitbox and transform
        if (!cm.hasComponent<TransformComponent>(entityA)) {
            continue;
        }

        HitboxComponent& hitboxA = hitboxArray->getData(entityA);
        TransformComponent& transformA = transformArray->getData(entityA);

        // Check against all other entities
        for (size_t j = i + 1; j < hitboxArray->size(); ++j) {
            Entity entityB = hitboxArray->getEntityForComponent(static_cast<int>(j));

            // Skip if same entity or no transform
            if (entityA == entityB || !cm.hasComponent<TransformComponent>(entityB)) {
                continue;
            }

            HitboxComponent& hitboxB = hitboxArray->getData(entityB);

            // Check collision mask - only collide if masks overlap
            if ((hitboxA.collisionMask & hitboxB.collisionMask) == 0) {
                continue;
            }

            TransformComponent& transformB = transformArray->getData(entityB);

            // Resolve collision and get separation vector
            float separationX, separationY;
            bool collided = CollisionUtils::resolveShapeCollision(
                hitboxA.shape, transformA.x, transformA.y,
                hitboxA.radius, hitboxA.width, hitboxA.height,
                hitboxB.shape, transformB.x, transformB.y,
                hitboxB.radius, hitboxB.width, hitboxB.height,
                separationX, separationY
            );

            if (collided) {
                // Separate entities (push both apart by half the separation distance)
                transformA.x += separationX * 0.5f;
                transformA.y += separationY * 0.5f;
                transformB.x -= separationX * 0.5f;
                transformB.y -= separationY * 0.5f;

                // Call callbacks on both entities
                hitboxA.onCollision(entityB);
                hitboxB.onCollision(entityA);
            }
        }
    }
}

void CollisionSystem::checkEntityVsTilemap(Engine& engine)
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

        // Check each entity with hitbox against tilemap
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

            // Convert to grid coordinates (relative to tilemap offset)
            int minGridX, minGridY, maxGridX, maxGridY;
            tilemap.worldToGrid(transform.x - entityRadius - tilemapOffsetX,
                              transform.y - entityRadius - tilemapOffsetY,
                              minGridX, minGridY);
            tilemap.worldToGrid(transform.x + entityRadius - tilemapOffsetX,
                              transform.y + entityRadius - tilemapOffsetY,
                              maxGridX, maxGridY);

            // Check only nearby tiles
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

                    // Skip if not solid
                    if (!props.isSolid) {
                        continue;
                    }

                    // Check collision mask
                    if ((hitbox.collisionMask & props.collisionMask) == 0) {
                        continue;
                    }

                    // Get tile world position
                    float tileWorldX, tileWorldY;
                    tilemap.gridToWorld(gx, gy, tileWorldX, tileWorldY);
                    tileWorldX += tilemapOffsetX;
                    tileWorldY += tilemapOffsetY;

                    // Resolve collision and get separation vector (tiles are always rectangles)
                    float separationX, separationY;
                    bool collided = CollisionUtils::resolveShapeCollision(
                        hitbox.shape, transform.x, transform.y,
                        hitbox.radius, hitbox.width, hitbox.height,
                        RECTANGLE, tileWorldX, tileWorldY,
                        0.0f, static_cast<float>(tilemap.tileSize),
                        static_cast<float>(tilemap.tileSize),
                        separationX, separationY
                    );

                    if (collided) {
                        // Push entity out of tile (tiles don't move, only entity moves)
                        transform.x += separationX;
                        transform.y += separationY;

                        // Call entity's collision callback
                        hitbox.onCollision(tilemapEntity);

                        // Call tile's collision callback if defined
                        if (props.onCollision) {
                            props.onCollision(entity);
                        }
                    }
                }
            }
        }
    }
}
