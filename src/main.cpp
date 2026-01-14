#include "engine/seriously.hpp"
#include "game/arena_game.hpp"
#include "game/player_controller.hpp"
#include "game/player_movement_component.hpp"
#include "game/dash_ability_component.hpp"
#include "game/camera_controller.hpp"

int main() {
    Engine engine;

    engine.core();

    // Register game-specific components
    engine.registerComponent<CameraControllerComponent>();
    engine.registerComponent<PlayerMovementComponent>();
    engine.registerComponent<DashAbilityComponent>();

    engine.initialize(1200, 800, "Arena Game - WASD: Move, Shift: Dash");

    // Setup the arena game
    ArenaGame::setupGame(engine);

    engine.run();

    return 0;
}
