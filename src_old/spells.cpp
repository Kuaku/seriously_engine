#include "spells.hpp"
#include "player.hpp"
#include "game.hpp"
#include <iostream>

void DashSpell::onCast(Player* caster) {
    caster->setIsDashing(true);
    caster->addForce(caster->getLastMoveDir() * dashForce, 0.0f);
}

void DashSpell::onUpdate(Player* caster, float deltaTime) {
}

void DashSpell::onExpire(Player* caster) {
    caster->setIsDashing(false);
}

void FireballSpell::onCast(Player* caster) {
    // This will be called from Player which has access to Game
}
