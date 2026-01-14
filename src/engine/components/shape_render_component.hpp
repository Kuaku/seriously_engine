#pragma once

enum Shape
{
    CIRCLE,
    RECTANGLE
};

class ShapeRenderComponent
{
public:
    Shape shape = CIRCLE;
    float radius = 10.0f;
    float width = 10.0f;
    float height = 10.0f;
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
    float a = 1.0f;
};
