#pragma once
#include "simple_renderer.hpp"
#include "../components/shape_render_component.hpp"
#include <cmath>

class ShapeComponentRenderer : public SimpleComponentRenderer<ShapeRenderComponent>
{
public:
    ShapeComponentRenderer() = default;
    ~ShapeComponentRenderer() override = default;

    void renderComponent(const RenderContext& context, Engine& engine, Entity entity, ShapeRenderComponent& shape) override;

private:
    void renderCircle(const RenderContext& context, int cx, int cy, float radius, const ShapeRenderComponent& shape);
    void renderRectangle(const RenderContext& context, int cx, int cy, float width, float height, const ShapeRenderComponent& shape);
};
