#pragma once
#include <SDL2/SDL.h>
#include <emscripten.h>
#include <vector>
#include <memory>
#include "tile_map.hpp"
#include "collision_system.hpp"
#include "camera.hpp"
#include "player.hpp"
#include "enemy.hpp"
#include "projectile.hpp"

class Game {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;

    TileMap tileMap;
    CollisionSystem collisionSystem;
    Camera camera;

    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<std::unique_ptr<Projectile>> projectiles;

    Uint32 lastTime;

    bool running;

public:
    Game();
    ~Game();

    bool initialize();
    void handleInput(float deltaTime);
    void update(float deltaTime);
    void render();
    void run();

    void spawnEnemy(float x, float y);
    void spawnProjectile(Vector2 position, Vector2 direction, float speed);

    Player* getPlayer() { return player.get(); }
    CollisionSystem* getCollisionSystem() { return &collisionSystem; }
    Camera* getCamera() { return &camera; }
};
