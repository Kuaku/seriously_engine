#pragma once
#include "../core/core_types.hpp"
#include <functional>

class Engine;

class RuntimeComponent
{
public:
    std::function<void(Engine&, Entity, float)> onUpdate;
    std::function<void(Engine&, Entity)> onInit;

    RuntimeComponent()
        : onUpdate(nullptr), onInit(nullptr) {}
};
