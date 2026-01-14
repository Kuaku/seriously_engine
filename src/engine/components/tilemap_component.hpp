#pragma once
#include "../core/core_types.hpp"
#include <cstdint>
#include <functional>
#include <unordered_map>
#include <vector>
#include <set>

struct TileProperties
{
    bool isSolid = false;
    bool isTrigger = false;
    uint64_t collisionMask = 0;
    uint64_t triggerMask = 0;

    // For now, we use simple color tinting
    // Later, this could be extended to support textures, animations, etc.
    int r = 255;
    int g = 255;
    int b = 255;
    int a = 255;

    std::function<void(Entity)> onCollision;
    std::function<void(Entity)> onEnter;
    std::function<void(Entity)> onExit;
};

class TileMapComponent
{
    public:
    int tileSize = 32;
    
    int gapSize = 0;
    
    int borderSize = 0;
    int borderColorR = 0;
    int borderColorG = 0;
    int borderColorB = 0;
    int borderColorA = 255;
    
    int gridWidth = 0;
    int gridHeight = 0;

    std::vector<uint8_t> tiles;
    std::unordered_map<uint8_t, TileProperties> tileProperties;

    // Track which entities are in each tile (key is tile index, not tile ID)
    std::unordered_map<int, std::set<Entity, EntityCompare>> tilesWithEntities;

    void registerTileProperties(uint8_t tileID, const TileProperties& properties);
    void setTile(int gridX, int gridY, uint8_t tileID);
    uint8_t getTile(int gridX, int gridY) const;
    void worldToGrid(float worldX, float worldY, int& gridX, int& gridY) const;
    void gridToWorld(int gridX, int gridY, float& worldX, float& worldY) const;
    bool isValidGridPosition(int gridX, int gridY) const;
    int gridToIndex(int gridX, int gridY) const;
};