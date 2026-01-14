#pragma once
#include <vector>
#include <SDL2/SDL.h>
#include "basic_types.hpp"

class TileMap {
    private:
        std::vector<std::vector<int>> tiles;
        int tileSize;
        int width, height;
        
    public:
        TileMap(int width, int height, int tileSize)
        : width(width), height(height), tileSize(tileSize) {
        tiles.resize(height, std::vector<int>(width, 0));
        
        // Create border walls as example
        for (int x = 0; x < width; x++) {
            tiles[0][x] = 1;
            tiles[height - 1][x] = 1;
        }
        for (int y = 0; y < height; y++) {
            tiles[y][0] = 1;
            tiles[y][width - 1] = 1;
        }
    }
    
    bool isWall(int tileX, int tileY) const {
        if (tileX < 0 || tileX >= width || tileY < 0 || tileY >= height) {
            return true;  // Out of bounds = wall
        }
        return tiles[tileY][tileX] == 1;
    }
    
    void setTile(int tileX, int tileY, int value) {
        if (tileX >= 0 && tileX < width && tileY >= 0 && tileY < height) {
            tiles[tileY][tileX] = value;
        }
    }
    
    int getTileSize() const { return tileSize; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    // Get tiles around a world position
    std::vector<SDL_Rect> getTilesAroundPoint(Vector2 worldPos, float checkRadius) const {
        std::vector<SDL_Rect> nearbyWalls;
        
        int minTileX = static_cast<int>((worldPos.x - checkRadius) / tileSize);
        int maxTileX = static_cast<int>((worldPos.x + checkRadius) / tileSize);
        int minTileY = static_cast<int>((worldPos.y - checkRadius) / tileSize);
        int maxTileY = static_cast<int>((worldPos.y + checkRadius) / tileSize);
        
        for (int ty = minTileY; ty <= maxTileY; ty++) {
            for (int tx = minTileX; tx <= maxTileX; tx++) {
                if (isWall(tx, ty)) {
                    SDL_Rect wallRect = {
                        tx * tileSize,
                        ty * tileSize,
                        tileSize,
                        tileSize
                    };
                    nearbyWalls.push_back(wallRect);
                }
            }
        }
        
        return nearbyWalls;
    }
    
    void render(SDL_Renderer* renderer, Vector2 cameraOffset) const {
        // Only render visible tiles
        int startTileX = std::max(0, static_cast<int>(cameraOffset.x / tileSize));
        int startTileY = std::max(0, static_cast<int>(cameraOffset.y / tileSize));
        int endTileX = std::min(width, static_cast<int>((cameraOffset.x + 800) / tileSize) + 1);
        int endTileY = std::min(height, static_cast<int>((cameraOffset.y + 600) / tileSize) + 1);
        
        for (int ty = startTileY; ty < endTileY; ty++) {
            for (int tx = startTileX; tx < endTileX; tx++) {
                int screenX = tx * tileSize - static_cast<int>(cameraOffset.x);
                int screenY = ty * tileSize - static_cast<int>(cameraOffset.y);
                
                if (tiles[ty][tx] == 1) {
                    // Wall tile
                    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
                    SDL_Rect rect = {screenX, screenY, tileSize, tileSize};
                    SDL_RenderFillRect(renderer, &rect);
                } else {
                    // Floor tile - draw grid
                    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
                    SDL_Rect rect = {screenX, screenY, tileSize, tileSize};
                    SDL_RenderDrawRect(renderer, &rect);
                }
            }
        }
    }

};