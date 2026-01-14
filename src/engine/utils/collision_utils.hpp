#pragma once
#include "../components/shape_render_component.hpp"

namespace CollisionUtils
{
    // Collision detection functions
    bool circleVsCircle(float x1, float y1, float r1,
                       float x2, float y2, float r2);

    bool circleVsRect(float circleX, float circleY, float radius,
                     float rectX, float rectY, float width, float height);

    bool rectVsRect(float x1, float y1, float w1, float h1,
                   float x2, float y2, float w2, float h2);

    bool checkShapeCollision(Shape shape1, float x1, float y1, float r1, float w1, float h1,
                            Shape shape2, float x2, float y2, float r2, float w2, float h2);

    // Collision resolution functions
    // These functions calculate the minimum translation vector (MTV) to separate overlapping shapes
    // Returns true if collision occurred and sets outDX, outDY to the separation vector

    bool resolveCircleVsCircle(float x1, float y1, float r1,
                              float x2, float y2, float r2,
                              float& outDX, float& outDY);

    bool resolveCircleVsRect(float circleX, float circleY, float radius,
                            float rectX, float rectY, float width, float height,
                            float& outDX, float& outDY);

    bool resolveRectVsRect(float x1, float y1, float w1, float h1,
                          float x2, float y2, float w2, float h2,
                          float& outDX, float& outDY);

    bool resolveShapeCollision(Shape shape1, float x1, float y1, float r1, float w1, float h1,
                              Shape shape2, float x2, float y2, float r2, float w2, float h2,
                              float& outDX, float& outDY);
}
