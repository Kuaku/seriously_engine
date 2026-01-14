#include "component_manager.hpp"

void ComponentManager::removeComponent(Entity entity, int componentType)
{
    if (entity.first >= entityComponentMasks.size()) {
        return;
    }
    entityComponentMasks[entity.first] &= ~(1ULL << componentType);
    auto& componentArray = componentArrays[componentType];
    componentArray->removeData(entity);
}

void ComponentManager::removeEntity(Entity entity)
{
    EntityID id = entity.first;
    if (id >= entityComponentMasks.size()) {
        return;
    }
    uint64_t mask = entityComponentMasks[id];
    for (int typeID = 0; mask != 0; ++typeID) {
        if (mask & 1) {
            removeComponent(entity, typeID);
        }
        mask >>= 1;
    }
    entityComponentMasks[id] = 0;
}

IComponentArray* ComponentManager::getComponentArrayByTypeIndex(std::type_index typeIndex)
{
    auto it = componentTypeMap.find(typeIndex);
    if (it == componentTypeMap.end()) {
        return nullptr;
    }
    int typeID = it->second;
    return componentArrays[typeID].get();
}

const IComponentArray* ComponentManager::getComponentArrayByTypeIndex(std::type_index typeIndex) const
{
    auto it = componentTypeMap.find(typeIndex);
    if (it == componentTypeMap.end()) {
        return nullptr;
    }
    int typeID = it->second;
    return componentArrays[typeID].get();
}
