#pragma once
#include "simple_renderer.hpp"
#include "../components/tilemap_component.hpp"

class TileMapComponentRenderer : public SimpleComponentRenderer<TileMapComponent>
{
public:
    TileMapComponentRenderer() = default;
    ~TileMapComponentRenderer() override = default;

    void renderComponent(const RenderContext& context, Engine& engine,
                        Entity entity, TileMapComponent& tilemap) override;

private:
    void renderTile(const RenderContext& context, const TileMapComponent& tilemap,
                   int gridX, int gridY, const TileProperties& props);
};
