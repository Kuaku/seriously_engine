#pragma once

class Camera2DComponent
{
public:
    bool active = false;
    float zoom = 1.0f;
    float viewportWidth = 800.0f;
    float viewportHeight = 600.0f;
};
