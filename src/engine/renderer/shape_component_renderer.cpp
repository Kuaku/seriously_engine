#include "shape_component_renderer.hpp"
#include "../core/engine.hpp"
#include "../components/transform_component.hpp"

void ShapeComponentRenderer::renderComponent(const RenderContext& context, Engine& engine, Entity entity, ShapeRenderComponent& shape)
{
    ComponentManager& componentManager = engine.getComponentManager();

    if (!componentManager.hasComponent<TransformComponent>(entity)) {
        return;
    }

    TransformComponent& transform = componentManager.getComponent<TransformComponent>(entity);

    // Convert world position to screen position
    int screenX, screenY;
    context.worldToScreen(transform.x, transform.y, screenX, screenY);

    if (shape.shape == CIRCLE) {
        renderCircle(context, screenX, screenY, shape.radius, shape);
    } else if (shape.shape == RECTANGLE) {
        renderRectangle(context, screenX, screenY, shape.width, shape.height, shape);
    }
}

void ShapeComponentRenderer::renderCircle(const RenderContext& context, int cx, int cy, float worldRadius, const ShapeRenderComponent& shape)
{
    SDL_SetRenderDrawColor(context.renderer,
        static_cast<Uint8>(shape.r * 255),
        static_cast<Uint8>(shape.g * 255),
        static_cast<Uint8>(shape.b * 255),
        static_cast<Uint8>(shape.a * 255));

    int radius = static_cast<int>(context.worldToScreenScale(worldRadius));

    // Draw filled circle using scanline algorithm
    for (int y = -radius; y <= radius; ++y) {
        int x = static_cast<int>(std::sqrt(radius * radius - y * y));
        SDL_RenderDrawLine(context.renderer, cx - x, cy + y, cx + x, cy + y);
    }
}

void ShapeComponentRenderer::renderRectangle(const RenderContext& context, int cx, int cy, float worldWidth, float worldHeight, const ShapeRenderComponent& shape)
{
    SDL_SetRenderDrawColor(context.renderer,
        static_cast<Uint8>(shape.r * 255),
        static_cast<Uint8>(shape.g * 255),
        static_cast<Uint8>(shape.b * 255),
        static_cast<Uint8>(shape.a * 255));

    int screenWidth = static_cast<int>(context.worldToScreenScale(worldWidth));
    int screenHeight = static_cast<int>(context.worldToScreenScale(worldHeight));

    SDL_Rect rect;
    rect.x = cx - screenWidth / 2;
    rect.y = cy - screenHeight / 2;
    rect.w = screenWidth;
    rect.h = screenHeight;

    SDL_RenderFillRect(context.renderer, &rect);
}
