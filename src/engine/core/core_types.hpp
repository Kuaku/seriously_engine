#pragma once
#include <utility>

// Entity types
typedef unsigned int EntityID;
typedef unsigned int EntityVersion;
typedef std::pair<EntityID, EntityVersion> Entity;

// Entity comparator for use in std::set and std::map
struct EntityCompare
{
    bool operator()(const Entity& a, const Entity& b) const {
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    }
};

// Forward declaration
class Engine;

// System priority
class Priority
{
public:
    int major;
    int minor;
};

// System interface
class ISystem
{
public:
    ISystem(int major, int minor) : priority{major, minor} {}
    virtual ~ISystem() = default;
    virtual void init(Engine& engine) {};
    virtual void update(Engine& engine, float deltaTime) {};
    virtual void render(Engine& engine) {};
    Priority getPriority() const { return priority; }
private:
    Priority priority;
};

// Include all component definitions
#include "../components/runtime_component.hpp"
#include "../components/transform_component.hpp"
#include "../components/shape_render_component.hpp"
#include "../components/camera_2d_component.hpp"
#include "../components/hitbox_component.hpp"
#include "../components/area_trigger_component.hpp"
#include "../components/tilemap_component.hpp"
#include "../components/velocity_component.hpp"