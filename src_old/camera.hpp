#pragma once
#include "basic_types.hpp"

class Camera {
private:
    Vector2 position;
    int screenWidth, screenHeight;

public:
    Camera(int screenW, int screenH)
        : position(0, 0), screenWidth(screenW), screenHeight(screenH) {}

    void followPlayer(Vector2 playerPos) {
        position.x = playerPos.x - screenWidth / 2.0f;
        position.y = playerPos.y - screenHeight / 2.0f;
    }

    Vector2 getOffset() const { return position; }

    int getScreenWidth() const { return screenWidth; }
    int getScreenHeight() const { return screenHeight; }
};
