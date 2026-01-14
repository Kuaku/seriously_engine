#include "simple_render_system.hpp"
#include "../core/engine.hpp"
#include "../ecs/component_array.hpp"
#include <algorithm>
#include <vector>

void SimpleRenderSystem::init(Engine& engine)
{
    ComponentManager& componentManager = engine.getComponentManager();

    // Cache component type IDs for all registered renderers
    for (auto& pair : renderers) {
        // We need to get the component type - this will be done at first render
        // since we can't easily extract the type from type_index at init
    }
}

void SimpleRenderSystem::render(Engine& engine)
{
    ComponentManager& componentManager = engine.getComponentManager();

    // Find first active camera
    ComponentArray<Camera2DComponent>* cameraArray = componentManager.getComponentArray<Camera2DComponent>();
    Entity cameraEntity;
    Camera2DComponent* activeCamera = nullptr;
    TransformComponent* cameraTransform = nullptr;

    for (size_t i = 0; i < cameraArray->size(); ++i) {
        Entity entity = cameraArray->getEntityForComponent(static_cast<int>(i));
        Camera2DComponent& camera = cameraArray->getData(entity);
        if (camera.active) {
            activeCamera = &camera;
            cameraEntity = entity;
            if (componentManager.hasComponent<TransformComponent>(entity)) {
                cameraTransform = &componentManager.getComponent<TransformComponent>(entity);
            }
            break;
        }
    }

    // Skip rendering if no active camera
    if (!activeCamera) {
        return;
    }

    // Build render context
    RenderContext context;
    context.renderer = engine.getRenderer();
    context.cameraEntity = cameraEntity;
    context.cameraX = cameraTransform ? cameraTransform->x : 0.0f;
    context.cameraY = cameraTransform ? cameraTransform->y : 0.0f;
    context.cameraZoom = activeCamera->zoom;
    context.viewportWidth = activeCamera->viewportWidth;
    context.viewportHeight = activeCamera->viewportHeight;
    context.screenWidth = engine.getScreenWidth();
    context.screenHeight = engine.getScreenHeight();
    context.scaleX = context.screenWidth / context.viewportWidth;
    context.scaleY = context.screenHeight / context.viewportHeight;

    ComponentArray<TransformComponent>* transformArray = componentManager.getComponentArray<TransformComponent>();

    // Gather all renderable entities with transforms
    struct RenderEntity {
        Entity entity;
        TransformComponent* transform;
        void* component;
        ISimpleComponentRenderer* renderer;
    };

    std::vector<RenderEntity> renderEntities;

    // Iterate through each registered renderer
    for (auto& pair : renderers) {
        RendererEntry& entry = pair.second;
        std::type_index typeIndex = pair.first;

        // Get the component array for this renderable component type
        IComponentArray* componentArray = componentManager.getComponentArrayByTypeIndex(typeIndex);
        if (!componentArray) {
            continue; // Component type not registered or no components of this type
        }

        // Iterate through all components of this type
        for (size_t i = 0; i < componentArray->size(); ++i) {
            Entity entity = componentArray->getEntityForComponent(static_cast<int>(i));

            // Only render entities that also have a transform
            if (componentManager.hasComponent<TransformComponent>(entity)) {
                TransformComponent& transform = transformArray->getData(entity);
                void* component = componentArray->getComponentPtr(static_cast<int>(i));

                renderEntities.push_back({
                    entity,
                    &transform,
                    component,
                    entry.renderer.get()
                });
            }
        }
    }

    // Sort entities by z (and y if y-sorting enabled)
    bool ySorting = engine.getYSorting();
    std::sort(renderEntities.begin(), renderEntities.end(),
        [ySorting](const RenderEntity& a, const RenderEntity& b) {
            if (a.transform->z != b.transform->z) {
                return a.transform->z < b.transform->z;
            }
            if (ySorting) {
                return a.transform->y < b.transform->y;
            }
            return false;
        });

    // Render each entity using its registered renderer
    for (const RenderEntity& re : renderEntities) {
        re.renderer->renderComponent(context, engine, re.entity, re.component);
    }
}
