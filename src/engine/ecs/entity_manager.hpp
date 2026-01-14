#pragma once
#include "../core/core_types.hpp"
#include <vector>



class EntityManager {
    public:
        EntityManager();
        ~EntityManager();
        Entity createEntity();
        void destroyEntity(Entity handle);
    private:
        std::vector<EntityID> free;
        std::vector<EntityVersion> versions;
        EntityID nextID;
};
