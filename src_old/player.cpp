#include "player.hpp"
#include "game.hpp"
#include <cmath>

extern Game* globalGame;

Player::Player(float x, float y, CollisionSystem* collisionSystem)
    : Entity(x, y, 25.0f, CollisionLayer::PLAYER) {
    setCollidesWith(CollisionLayer::WALL | CollisionLayer::ENEMY);
    dashSpell = std::make_unique<DashSpell>();
    fireballSpell = std::make_unique<FireballSpell>(collisionSystem);
}

void Player::dash() {
    dashSpell->cast(this);
}

void Player::castFireball() {
    if (fireballSpell->isOnCooldown()) return;

    if (globalGame) {
        
        globalGame->spawnProjectile(position, last_move_dir, 500.0f);

        fireballSpell->cast(this);
    }
}

void Player::update(float deltaTime) {
    dashSpell->update(this, deltaTime);
    fireballSpell->update(this, deltaTime);

    velocity = velocity * std::pow(friction, -deltaTime);
    movement_velocity = movement_velocity * std::pow(friction, -deltaTime);

    if (velocity.length() < 10.0f) {
        velocity = Vector2(0, 0);
    }

    position = position + velocity * deltaTime + movement_velocity * deltaTime;
}
