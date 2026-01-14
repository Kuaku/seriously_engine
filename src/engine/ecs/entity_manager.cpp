#include "entity_manager.hpp"

EntityManager::EntityManager()
    : nextID(0)
{
}

EntityManager::~EntityManager()
{
}

Entity EntityManager::createEntity()
{
    EntityID id;
    if (!free.empty()) {
        id = free.back();
        free.pop_back();
    } else {
        id = nextID++;
        versions.push_back(0);
    }
    return std::make_pair(id, versions[id]);
}

void EntityManager::destroyEntity(Entity handle)
{
    EntityID id = handle.first;
    EntityVersion version = handle.second;

    if (id >= versions.size() || versions[id] != version) {
        // Invalid handle
        return;
    }

    versions[id]++;
    free.push_back(id);
}