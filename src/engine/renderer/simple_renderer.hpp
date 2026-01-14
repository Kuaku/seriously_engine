#pragma once
#include "../core/core_types.hpp"
#include <SDL2/SDL.h>

struct RenderContext
{
    SDL_Renderer* renderer;

    // Camera information
    Entity cameraEntity;
    float cameraX;
    float cameraY;
    float cameraZoom;

    // Viewport to screen mapping
    float viewportWidth;
    float viewportHeight;
    int screenWidth;
    int screenHeight;
    float scaleX;
    float scaleY;

    // Helper function to transform world coordinates to screen coordinates
    void worldToScreen(float worldX, float worldY, int& screenX, int& screenY) const {
        float relX = (worldX - cameraX) * cameraZoom;
        float relY = (worldY - cameraY) * cameraZoom;

        screenX = static_cast<int>((relX + viewportWidth * 0.5f) * scaleX);
        screenY = static_cast<int>((viewportHeight * 0.5f - relY) * scaleY);
    }

    // Helper to scale world size to screen size
    float worldToScreenScale(float worldSize) const {
        return worldSize * cameraZoom * scaleX;
    }
};

class ISimpleComponentRenderer
{
public:
    virtual ~ISimpleComponentRenderer() = default;
    virtual void renderComponent(const RenderContext& context, Engine& engine, Entity entity, void* component) = 0;
};

template<typename T>
class SimpleComponentRenderer : public ISimpleComponentRenderer
{
public:
    virtual ~SimpleComponentRenderer() = default;
    virtual void renderComponent(const RenderContext& context, Engine& engine, Entity entity, T& component) = 0;

    void renderComponent(const RenderContext& context, Engine& engine, Entity entity, void* component) override {
        renderComponent(context, engine, entity, *static_cast<T*>(component));
    }
};
