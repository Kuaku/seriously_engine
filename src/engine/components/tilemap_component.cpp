#include "tilemap_component.hpp"
#include <stdexcept>

void TileMapComponent::registerTileProperties(uint8_t tileID, const TileProperties& properties)
{
    tileProperties[tileID] = properties;
}

void TileMapComponent::setTile(int gridX, int gridY, uint8_t tileID)
{
    if (!isValidGridPosition(gridX, gridY)) {
        return;
    }

    int index = gridToIndex(gridX, gridY);
    tiles[index] = tileID;
}

uint8_t TileMapComponent::getTile(int gridX, int gridY) const
{
    if (!isValidGridPosition(gridX, gridY)) {
        return 0; // Return empty tile for out-of-bounds
    }

    int index = gridToIndex(gridX, gridY);
    return tiles[index];
}

void TileMapComponent::worldToGrid(float worldX, float worldY, int& gridX, int& gridY) const
{
    int fullTileSize = tileSize + gapSize;
    gridX = static_cast<int>(worldX / fullTileSize);
    gridY = static_cast<int>(worldY / fullTileSize);
}

void TileMapComponent::gridToWorld(int gridX, int gridY, float& worldX, float& worldY) const
{
    int fullTileSize = tileSize + gapSize;
    // Return center of tile
    worldX = gridX * fullTileSize + tileSize * 0.5f;
    worldY = gridY * fullTileSize + tileSize * 0.5f;
}

bool TileMapComponent::isValidGridPosition(int gridX, int gridY) const
{
    return gridX >= 0 && gridX < gridWidth && gridY >= 0 && gridY < gridHeight;
}

int TileMapComponent::gridToIndex(int gridX, int gridY) const
{
    return gridY * gridWidth + gridX;
}
