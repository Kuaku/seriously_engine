#pragma once

// Forward declaration
class Entity;

// Collision layer bitmask enum
enum class CollisionLayer {
    PLAYER = 1 << 0,
    ENEMY  = 1 << 1,
    PROJECTILE = 1 << 2,
    WALL = 1 << 3
};

// Bitwise OR operator for combining layers
inline CollisionLayer operator|(CollisionLayer a, CollisionLayer b) {
    return static_cast<CollisionLayer>(static_cast<int>(a) | static_cast<int>(b));
}

// Check if a layer set contains a specific layer
inline bool hasLayer(CollisionLayer layers, CollisionLayer layer) {
    return (static_cast<int>(layers) & static_cast<int>(layer)) != 0;
}
