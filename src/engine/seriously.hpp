#pragma once
// Seriously Engine - Main include file
// Include this file in your game to access the engine API

// Core
#include "core/engine.hpp"
#include "core/core_types.hpp"

// ECS
#include "ecs/entity_manager.hpp"
#include "ecs/component_manager.hpp"
#include "ecs/component_array.hpp"
#include "ecs/system_manager.hpp"

// Components
#include "components/runtime_component.hpp"
#include "components/transform_component.hpp"
#include "components/shape_render_component.hpp"
#include "components/camera_2d_component.hpp"
#include "components/hitbox_component.hpp"
#include "components/area_trigger_component.hpp"
#include "components/tilemap_component.hpp"

// Systems
#include "systems/runtime_system.hpp"
#include "systems/simple_render_system.hpp"
