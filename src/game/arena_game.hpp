#pragma once
#include "../engine/seriously.hpp"
#include "player_controller.hpp"
#include "player_movement_component.hpp"
#include "dash_ability_component.hpp"
#include "camera_controller.hpp"
#include <cstdio>

class ArenaGame
{
public:
    static void setupGame(Engine& engine)
    {
        printf("=== ArenaGame::setupGame() - Starting game setup ===\n");

        // Create tilemap arena
        printf("Creating arena tilemap...\n");
        Entity tilemap = createArena(engine);
        printf("Arena created: Entity(%d, %d)\n", tilemap.first, tilemap.second);

        // Create player
        printf("Creating player...\n");
        Entity player = createPlayer(engine);
        printf("Player created: Entity(%d, %d)\n", player.first, player.second);

        Entity enemy = createEnemy(engine);
        printf("Enemy created: Entity(%d, %d)\n", enemy.first, enemy.second);

        // Create camera
        printf("Creating camera...\n");
        Entity camera = createCamera(engine, player);
        printf("Camera created: Entity(%d, %d)\n", camera.first, camera.second);

        printf("=== ArenaGame::setupGame() - Game setup complete! ===\n");

        // Make camera follow player (optional - for now camera is static)
        // You could add a CameraFollowComponent here later
    }

private:
    static Entity createCamera(Engine& engine, Entity target = Entity{0,0})
    {
        Entity camera = engine.createEntity();

        Camera2DComponent cam;
        cam.active = true;
        cam.zoom = 1.0f;
        cam.viewportWidth = 1200.0f;
        cam.viewportHeight = 800.0f;
        engine.addComponent(camera, cam);

        TransformComponent camTransform;
        camTransform.x = 400.0f; // Center camera on arena
        camTransform.y = 300.0f;
        camTransform.z = 0.0f;
        engine.addComponent(camera, camTransform);

        CameraControllerComponent camController;
        camController.target = target;
        engine.addComponent(camera, camController);

        RuntimeComponent camControllerRuntime = createCameraController();
        engine.addComponent(camera, camControllerRuntime);

        return camera;
    }

    static Entity createEnemy(Engine& engine) {
        Entity enemy = engine.createEntity();

        TransformComponent transform;
        transform.x = 600.0f;
        transform.y = 300.0f;
        transform.z = 1.0f;
        engine.addComponent(enemy, transform);

        ShapeRenderComponent shape;
        shape.shape = CIRCLE;
        shape.radius = 16.0f;
        shape.r = 1.0f; // Blue
        shape.g = 0.0f;
        shape.b = 0.0f;
        shape.a = 1.0f;
        engine.addComponent(enemy, shape);

        HitboxComponent hitbox;
        hitbox.shape = CIRCLE;
        hitbox.radius = 16.0f;
        hitbox.collisionMask = 0xFFFFFFFFFFFFFFFF;
        engine.addComponent(enemy, hitbox);

        return enemy;
    }

    static Entity createArena(Engine& engine)
    {
        Entity tilemap = engine.createEntity();

        TileMapComponent map;
        map.tileSize = 32;
        map.gapSize = 0;
        map.gridWidth = 25;
        map.gridHeight = 19;
        map.tiles.resize(25 * 19, 0); // Initialize with empty tiles

        // Border settings (optional)
        map.borderSize = 1;
        map.borderColorR = 64;
        map.borderColorG = 64;
        map.borderColorB = 64;
        map.borderColorA = 255;

        // Define tile properties
        // Tile 0: Empty (no collision, no render)

        // Tile 1: Wall (solid, gray)
        TileProperties wallProps;
        wallProps.isSolid = true;
        wallProps.collisionMask = 0xFFFFFFFFFFFFFFFF; // Collides with everything
        wallProps.r = 100;
        wallProps.g = 100;
        wallProps.b = 100;
        wallProps.a = 255;
        map.registerTileProperties(1, wallProps);

        // Tile 2: Floor (non-solid, darker gray)
        TileProperties floorProps;
        floorProps.isSolid = false;
        floorProps.r = 60;
        floorProps.g = 60;
        floorProps.b = 60;
        floorProps.a = 255;
        map.registerTileProperties(2, floorProps);

        // Build arena layout
        // Fill interior with floor tiles
        for (int y = 1; y < map.gridHeight - 1; ++y) {
            for (int x = 1; x < map.gridWidth - 1; ++x) {
                map.setTile(x, y, 2); // Floor
            }
        }

        // Create wall border around the arena
        for (int x = 0; x < map.gridWidth; ++x) {
            map.setTile(x, 0, 1); // Bottom wall
            map.setTile(x, map.gridHeight - 1, 1); // Top wall
        }
        for (int y = 0; y < map.gridHeight; ++y) {
            map.setTile(0, y, 1); // Left wall
            map.setTile(map.gridWidth - 1, y, 1); // Right wall
        }

        // Add some obstacles in the arena
        // Center pillar
        map.setTile(12, 9, 1);
        map.setTile(13, 9, 1);
        map.setTile(12, 10, 1);
        map.setTile(13, 10, 1);

        // Corner obstacles
        map.setTile(3, 3, 1);
        map.setTile(3, 4, 1);
        map.setTile(4, 3, 1);

        map.setTile(21, 3, 1);
        map.setTile(21, 4, 1);
        map.setTile(20, 3, 1);

        map.setTile(3, 15, 1);
        map.setTile(3, 14, 1);
        map.setTile(4, 15, 1);

        map.setTile(21, 15, 1);
        map.setTile(21, 14, 1);
        map.setTile(20, 15, 1);

        engine.addComponent(tilemap, map);

        TransformComponent tilemapTransform;
        tilemapTransform.x = 0.0f;
        tilemapTransform.y = 0.0f;
        tilemapTransform.z = -1.0f; // Render behind everything
        engine.addComponent(tilemap, tilemapTransform);

        return tilemap;
    }

    static Entity createPlayer(Engine& engine)
    {
        Entity player = engine.createEntity();

        // Transform - start in center of arena
        TransformComponent transform;
        transform.x = 400.0f;
        transform.y = 300.0f;
        transform.z = 1.0f; // Render above floor
        engine.addComponent(player, transform);

        // Visual - red circle
        ShapeRenderComponent shape;
        shape.shape = CIRCLE;
        shape.radius = 16.0f;
        shape.r = 0.0f; // Red
        shape.g = 0.0f;
        shape.b = 1.0f;
        shape.a = 1.0f;
        engine.addComponent(player, shape);

        // Hitbox - same size as visual
        HitboxComponent hitbox;
        hitbox.shape = CIRCLE;
        hitbox.radius = 16.0f;
        hitbox.collisionMask = 0xFFFFFFFFFFFFFFFF; // Collides with everything
        engine.addComponent(player, hitbox);

        // Velocity component for physics-based movement
        VelocityComponent velocity;
        velocity.vx = 0.0f;
        velocity.vy = 0.0f;
        engine.addComponent(player, velocity);

        // Player movement physics data
        PlayerMovementComponent movement;
        movement.maxSpeed = 200.0f;       // Reduced from 300
        movement.acceleration = 1500.0f;
        movement.friction = 15.0f;        // Increased from 10
        engine.addComponent(player, movement);

        // Dash ability
        DashAbilityComponent dash;
        dash.dashForce = 500.0f;          // Increased from 500
        dash.dashDuration = 0.1f;
        dash.cooldown = 1.0f;
        engine.addComponent(player, dash);

        // Player controller runtime behavior
        engine.addComponent(player, createPlayerController());

        return player;
    }
};
