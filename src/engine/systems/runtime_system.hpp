#pragma once
#include "../core/core_types.hpp"

static const int RUNTIME_SYSTEM_PRIORITY_MAJOR = 5;
static const int RUNTIME_SYSTEM_PRIORITY_MINOR = 0;


class RuntimeSystem : public ISystem
{
    public:
        RuntimeSystem() : ISystem(RUNTIME_SYSTEM_PRIORITY_MAJOR, RUNTIME_SYSTEM_PRIORITY_MINOR) {}
        ~RuntimeSystem() override = default;

        void init(Engine& engine) override;
        void update(Engine& engine, float deltaTime) override;
};