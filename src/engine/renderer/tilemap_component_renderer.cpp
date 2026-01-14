#include "tilemap_component_renderer.hpp"
#include "../core/engine.hpp"
#include "../components/transform_component.hpp"
#include <SDL2/SDL.h>

void TileMapComponentRenderer::renderComponent(const RenderContext& context, Engine& engine,
                                               Entity entity, TileMapComponent& tilemap)
{
    ComponentManager& componentManager = engine.getComponentManager();

    // Get tilemap transform (for offset positioning)
    TransformComponent* tilemapTransform = nullptr;
    if (componentManager.hasComponent<TransformComponent>(entity)) {
        tilemapTransform = &componentManager.getComponent<TransformComponent>(entity);
    }

    float offsetX = tilemapTransform ? tilemapTransform->x : 0.0f;
    float offsetY = tilemapTransform ? tilemapTransform->y : 0.0f;

    // Calculate visible tile range based on camera viewport
    // For optimization, we only render tiles visible on screen
    int fullTileSize = tilemap.tileSize + tilemap.gapSize;

    // Calculate camera bounds in world space
    float camLeft = context.cameraX - (context.viewportWidth / (2.0f * context.cameraZoom));
    float camRight = context.cameraX + (context.viewportWidth / (2.0f * context.cameraZoom));
    float camTop = context.cameraY + (context.viewportHeight / (2.0f * context.cameraZoom));
    float camBottom = context.cameraY - (context.viewportHeight / (2.0f * context.cameraZoom));

    // Convert to grid coordinates
    int minGridX, minGridY, maxGridX, maxGridY;
    tilemap.worldToGrid(camLeft - offsetX, camBottom - offsetY, minGridX, minGridY);
    tilemap.worldToGrid(camRight - offsetX, camTop - offsetY, maxGridX, maxGridY);

    // Clamp to valid grid range (with 1 tile padding to avoid edge artifacts)
    minGridX = (minGridX < 0) ? 0 : minGridX;
    minGridY = (minGridY < 0) ? 0 : minGridY;
    maxGridX = (maxGridX >= tilemap.gridWidth) ? tilemap.gridWidth - 1 : maxGridX;
    maxGridY = (maxGridY >= tilemap.gridHeight) ? tilemap.gridHeight - 1 : maxGridY;

    // Render tiles
    for (int gy = minGridY; gy <= maxGridY; ++gy) {
        for (int gx = minGridX; gx <= maxGridX; ++gx) {
            uint8_t tileID = tilemap.getTile(gx, gy);

            // Skip empty tiles (tileID 0)
            if (tileID == 0) {
                continue;
            }

            // Get tile properties
            auto it = tilemap.tileProperties.find(tileID);
            if (it == tilemap.tileProperties.end()) {
                continue; // No properties defined for this tile
            }

            const TileProperties& props = it->second;
            renderTile(context, tilemap, gx, gy, props);
        }
    }
}

void TileMapComponentRenderer::renderTile(const RenderContext& context,
                                          const TileMapComponent& tilemap,
                                          int gridX, int gridY,
                                          const TileProperties& props)
{
    // Get tile world position (center)
    float worldX, worldY;
    tilemap.gridToWorld(gridX, gridY, worldX, worldY);

    // Convert to screen coordinates
    int screenX, screenY;
    context.worldToScreen(worldX, worldY, screenX, screenY);

    // Calculate tile size on screen
    float screenTileSize = context.worldToScreenScale(static_cast<float>(tilemap.tileSize));

    // Calculate tile rectangle (centered on position)
    SDL_Rect tileRect;
    tileRect.x = screenX - static_cast<int>(screenTileSize / 2);
    tileRect.y = screenY - static_cast<int>(screenTileSize / 2);
    tileRect.w = static_cast<int>(screenTileSize);
    tileRect.h = static_cast<int>(screenTileSize);

    // Render tile fill
    SDL_SetRenderDrawColor(context.renderer,
        static_cast<Uint8>(props.r),
        static_cast<Uint8>(props.g),
        static_cast<Uint8>(props.b),
        static_cast<Uint8>(props.a));
    SDL_RenderFillRect(context.renderer, &tileRect);

    // Render border if enabled
    if (tilemap.borderSize > 0) {
        SDL_SetRenderDrawColor(context.renderer,
            static_cast<Uint8>(tilemap.borderColorR),
            static_cast<Uint8>(tilemap.borderColorG),
            static_cast<Uint8>(tilemap.borderColorB),
            static_cast<Uint8>(tilemap.borderColorA));

        // Draw border lines
        for (int i = 0; i < tilemap.borderSize; ++i) {
            SDL_Rect borderRect;
            borderRect.x = tileRect.x - i;
            borderRect.y = tileRect.y - i;
            borderRect.w = tileRect.w + i * 2;
            borderRect.h = tileRect.h + i * 2;
            SDL_RenderDrawRect(context.renderer, &borderRect);
        }
    }
}
