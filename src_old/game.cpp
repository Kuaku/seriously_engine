#include "game.hpp"
#include <emscripten.h>
#include <iostream>
#include <cstdlib>

Game* globalGame = nullptr;

void emscriptenGameLoop() {
    if (globalGame) {
        globalGame->run();
    }
}

Game::Game()
    : window(nullptr), renderer(nullptr),
      tileMap(50, 50, 64),
      collisionSystem(&tileMap),
      camera(800, 600),
      lastTime(0), running(true) {}

Game::~Game() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Game::initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        return false;
    }

    window = SDL_CreateWindow(
        "ARPG - WASD: move, Left Shift: dash, Left Click: fireball, Space: spawn enemy",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        800, 600,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        return false;
    }

    player = std::make_unique<Player>(1600, 1600, &collisionSystem);
    collisionSystem.addEntity(player.get());

    for (int i = 10; i < 20; i++) {
        tileMap.setTile(i, 15, 1);
        tileMap.setTile(20, i, 1);
    }

    for (int i = 0; i < 3; i++) {
        float x = 1000 + (rand() % 1000);
        float y = 1000 + (rand() % 1000);
        spawnEnemy(x, y);
    }

    lastTime = SDL_GetTicks();

    globalGame = this;
    emscripten_set_main_loop(emscriptenGameLoop, 0, 1);

    return true;
}

void Game::handleInput(float deltaTime) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            emscripten_cancel_main_loop();
            running = false;
        }

        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            player->castFireball();
        }

        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_SPACE) {
            float x = 200 + (rand() % 800);
            float y = 200 + (rand() % 800);
            spawnEnemy(x, y);
        }

        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_LSHIFT) {
            player->dash();
        }
    }

    const Uint8* keystate = SDL_GetKeyboardState(NULL);
    Vector2 inputDir(0, 0);

    if (keystate[SDL_SCANCODE_W]) inputDir.y -= 1;
    if (keystate[SDL_SCANCODE_S]) inputDir.y += 1;
    if (keystate[SDL_SCANCODE_A]) inputDir.x -= 1;
    if (keystate[SDL_SCANCODE_D]) inputDir.x += 1;

    player->addUserInput(inputDir, deltaTime);
}

void Game::update(float deltaTime) {
    player->update(deltaTime);

    for (auto& enemy : enemies) {
        enemy->update(deltaTime);
    }

    for (auto& projectile : projectiles) {
        projectile->update(deltaTime);
    }

    collisionSystem.update();

    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [this](const std::unique_ptr<Enemy>& e) {
                if (!e->isActive()) {
                    collisionSystem.removeEntity(e.get());
                    return true;
                }
                return false;
            }),
        enemies.end()
    );

    projectiles.erase(
        std::remove_if(projectiles.begin(), projectiles.end(),
            [this](const std::unique_ptr<Projectile>& p) {
                if (!p->isActive()) {
                    collisionSystem.removeEntity(p.get());
                    return true;
                }
                return false;
            }),
        projectiles.end()
    );

    camera.followPlayer(player->getPosition());
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
    SDL_RenderClear(renderer);

    Vector2 cameraOffset = camera.getOffset();

    tileMap.render(renderer, cameraOffset);

    player->render(renderer, cameraOffset);

    for (auto& enemy : enemies) {
        enemy->render(renderer, cameraOffset);
    }

    for (auto& projectile : projectiles) {
        projectile->render(renderer, cameraOffset);
    }

    SDL_RenderPresent(renderer);
}

void Game::run() {
    Uint32 currentTime = SDL_GetTicks();
    float deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;

    if (deltaTime > 0.05f) deltaTime = 0.05f;

    handleInput(deltaTime);
    update(deltaTime);
    render();
}

void Game::spawnEnemy(float x, float y) {
    auto enemy = std::make_unique<Enemy>(x, y, player.get());
    collisionSystem.addEntity(enemy.get());
    enemies.push_back(std::move(enemy));
}

void Game::spawnProjectile(Vector2 position, Vector2 direction, float speed) {
    auto projectile = std::make_unique<Projectile>(position, direction, speed, &collisionSystem);
    collisionSystem.addEntity(projectile.get());
    projectiles.push_back(std::move(projectile));
}
