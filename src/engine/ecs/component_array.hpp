#pragma once
#include "../core/core_types.hpp"
#include <vector>
#include <stdexcept>
#include <cassert>

class IComponentArray
{
public:
    virtual ~IComponentArray() = default;
    virtual void removeData(Entity entity) = 0;
    virtual size_t size() const = 0;
    virtual Entity getEntityForComponent(int index) const = 0;
    virtual void* getComponentPtr(int index) = 0;
};

template<typename T>
class ComponentArray : public IComponentArray
{
public:
    ComponentArray(size_t initialCapacity = 1000);
    ~ComponentArray() = default;

    void insertData(Entity entity, const T& component);
    void removeData(Entity entity) override;
    T& getData(Entity entity);
    const T& getData(Entity entity) const;

    bool hasComponent(Entity entity) const;
    size_t size() const override { return components.size(); }

    std::vector<T>& getComponents() { return components; }
    const std::vector<T>& getComponents() const { return components; }

    Entity getEntityForComponent(int index) const override;
    void* getComponentPtr(int index) override;

private:
    std::vector<T> components;              
    std::vector<int> entityToIndex;         
    std::vector<Entity> indexToEntity;    
};

template<typename T>
ComponentArray<T>::ComponentArray(size_t initialCapacity)
{
    components.reserve(initialCapacity);
    entityToIndex.reserve(initialCapacity);
    indexToEntity.reserve(initialCapacity);
}

template<typename T>
void ComponentArray<T>::insertData(Entity entity, const T& component)
{
    EntityID id = entity.first;

    if (id >= entityToIndex.size()) {
        entityToIndex.resize(id + 1, -1);
    }

    if (entityToIndex[id] != -1) {
        components[entityToIndex[id]] = component;
        return;
    }

    size_t newIndex = components.size();
    components.emplace_back(component);
    indexToEntity.push_back(entity);
    entityToIndex[id] = static_cast<int>(newIndex);
}

template<typename T>
void ComponentArray<T>::removeData(Entity entity)
{
    EntityID id = entity.first;

    if (id >= entityToIndex.size()) {
        return;
    }

    int index = entityToIndex[id];
    if (index == -1) {
        return; 
    }

    size_t lastIndex = components.size() - 1;

    if (static_cast<size_t>(index) != lastIndex) {
        components[index] = std::move(components[lastIndex]);

        Entity lastEntity = indexToEntity[lastIndex];
        entityToIndex[lastEntity.first] = index;
        indexToEntity[index] = lastEntity;
    }

    components.pop_back();
    indexToEntity.pop_back();
    entityToIndex[id] = -1;
}

template<typename T>
T& ComponentArray<T>::getData(Entity entity)
{
    EntityID id = entity.first;

    if (id >= entityToIndex.size()) {
        throw std::out_of_range("ComponentArray::getData - Entity ID out of range");
    }

    int index = entityToIndex[id];
    if (index == -1) {
        throw std::runtime_error("ComponentArray::getData - Entity does not have this component");
    }

    return components[index];
}

template<typename T>
const T& ComponentArray<T>::getData(Entity entity) const
{
    EntityID id = entity.first;

    if (id >= entityToIndex.size()) {
        throw std::out_of_range("ComponentArray::getData - Entity ID out of range");
    }

    int index = entityToIndex[id];
    if (index == -1) {
        throw std::runtime_error("ComponentArray::getData - Entity does not have this component");
    }

    return components[index];
}

template<typename T>
bool ComponentArray<T>::hasComponent(Entity entity) const
{
    EntityID id = entity.first;

    if (id >= entityToIndex.size()) {
        return false;
    }

    return entityToIndex[id] != -1;
}

template<typename T>
Entity ComponentArray<T>::getEntityForComponent(int index) const
{
    if (index < 0 || static_cast<size_t>(index) >= indexToEntity.size()) {
        throw std::out_of_range("ComponentArray::getEntityForComponent - Index out of range");
    }

    return indexToEntity[index];
}

template<typename T>
void* ComponentArray<T>::getComponentPtr(int index)
{
    if (index < 0 || static_cast<size_t>(index) >= components.size()) {
        throw std::out_of_range("ComponentArray::getComponentPtr - Index out of range");
    }

    return &components[index];
}