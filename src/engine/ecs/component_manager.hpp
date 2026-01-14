#pragma once
#include "../core/core_types.hpp"
#include "component_array.hpp"
#include <unordered_map>
#include <typeindex>

class ComponentManager
{
    public:
        ComponentManager() = default;
        ~ComponentManager() = default;
        template<typename T>
        int registerComponent();
        template<typename T>
        void addComponent(Entity entity, const T& component);
        template<typename T>
        void removeComponent(Entity entity);
        void removeComponent(Entity entity, int componentType); 
        template<typename T>
        T& getComponent(Entity entity);
        template<typename T>
        bool hasComponent(Entity entity) const;
        template<typename T>
        ComponentArray<T>* getComponentArray();
        void removeEntity(Entity entity);
        template<typename T>
        int getComponentType();
        template<typename T>
        int getComponentType() const;
        IComponentArray* getComponentArrayByTypeIndex(std::type_index typeIndex);
        const IComponentArray* getComponentArrayByTypeIndex(std::type_index typeIndex) const;

    private:
        std::vector<std::unique_ptr<IComponentArray>> componentArrays;    
        std::unordered_map<std::type_index, int> componentTypeMap;
        std::vector<uint64_t> entityComponentMasks;
};

template<typename T>
int ComponentManager::registerComponent()
{
    std::type_index typeIndex = std::type_index(typeid(T));
    if (componentTypeMap.find(typeIndex) != componentTypeMap.end()) {
        return componentTypeMap[typeIndex];
    }

    componentTypeMap[typeIndex] = static_cast<int>(componentArrays.size());
    componentArrays.push_back(std::make_unique<ComponentArray<T>>());
    
    return static_cast<int>(componentArrays.size() - 1);
}

template<typename T>
void ComponentManager::addComponent(Entity entity, const T& component)
{
    if (entity.first >= entityComponentMasks.size()) {
        entityComponentMasks.resize(entity.first + 1, 0);
    }
    entityComponentMasks[entity.first] |= (1ULL << getComponentType<T>());
    getComponentArray<T>()->insertData(entity, component);
}

template<typename T>
void ComponentManager::removeComponent(Entity entity)
{
    if (entity.first >= entityComponentMasks.size()) {
        return;
    }
    entityComponentMasks[entity.first] &= ~(1ULL << getComponentType<T>());
    getComponentArray<T>()->removeData(entity);
}

template<typename T>
T& ComponentManager::getComponent(Entity entity)
{
    return getComponentArray<T>()->getData(entity);
}

template<typename T>
bool ComponentManager::hasComponent(Entity entity) const
{
    EntityID id = entity.first;
    if (id >= entityComponentMasks.size()) {
        return false;
    }
    return (entityComponentMasks[id] & (1ULL << getComponentType<T>())) != 0;
}

template<typename T>
ComponentArray<T>* ComponentManager::getComponentArray()
{
    std::type_index typeIndex = std::type_index(typeid(T));
    auto it = componentTypeMap.find(typeIndex);
    if (it == componentTypeMap.end()) {
        throw std::runtime_error("ComponentManager::getComponentArray - Component type not registered");
    }

    int typeID = it->second;
    return static_cast<ComponentArray<T>*>(componentArrays[typeID].get());
}

template<typename T>
int ComponentManager::getComponentType()
{
    return const_cast<const ComponentManager*>(this)->getComponentType<T>();
}

template<typename T>
int ComponentManager::getComponentType() const
{
    std::type_index typeIndex = std::type_index(typeid(T));
    auto it = componentTypeMap.find(typeIndex);
    if (it == componentTypeMap.end()) {
        throw std::runtime_error("ComponentManager::getComponentType - Component type not registered");
    }

    return it->second;
}