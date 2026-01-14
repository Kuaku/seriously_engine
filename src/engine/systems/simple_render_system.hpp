#pragma once
#include "../core/core_types.hpp"
#include "../renderer/simple_renderer.hpp"

#include <unordered_map>
#include <typeindex>
#include <memory>

static const int SIMPLE_RENDER_SYSTEM_PRIORITY_MAJOR = 10;
static const int SIMPLE_RENDER_SYSTEM_PRIORITY_MINOR = 0;

class SimpleRenderSystem : public ISystem
{
public:
    SimpleRenderSystem() : ISystem(SIMPLE_RENDER_SYSTEM_PRIORITY_MAJOR, SIMPLE_RENDER_SYSTEM_PRIORITY_MINOR) {}
    ~SimpleRenderSystem() override = default;

    void init(Engine& engine) override;
    void render(Engine& engine) override;

    template<typename T>
    void registerRenderHandler(std::unique_ptr<ISimpleComponentRenderer> renderer)
    {
        std::type_index typeIndex = std::type_index(typeid(T));
        int componentType = -1;
        renderers[typeIndex] = {std::move(renderer), componentType};
    }

private:
    struct RendererEntry {
        std::unique_ptr<ISimpleComponentRenderer> renderer;
        int componentType;
    };

    std::unordered_map<std::type_index, RendererEntry> renderers;
};

