#pragma once
#include "../core/core_types.hpp"
#include <memory>
#include <vector>

class SystemManager
{
    public:
        SystemManager() = default;
        ~SystemManager() = default;
        
        void registerSystem(std::unique_ptr<ISystem> system);
        void initSystems(Engine& engine);
        void updateSystems(Engine& engine, float deltaTime);
        void renderSystems(Engine& engine);
    private:
        std::vector<std::vector<std::unique_ptr<ISystem>>> systems;
};