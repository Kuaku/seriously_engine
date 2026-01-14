#pragma once
#include "entity.hpp"
#include <iostream>

class Player;
class Projectile;
class CollisionSystem;

class Spell {
private:
    float duration;
    float elapsed;
    float cooldown;
    float cooldownTimer;
    bool active;

public:
    Spell(float dur, float cool)
        : duration(dur), elapsed(0), cooldown(cool), cooldownTimer(0), active(false) {}

    virtual ~Spell() = default;

    void cast(Player* caster) {
        if (cooldownTimer <= 0 && !active) {
            active = true;
            elapsed = 0;
            onCast(caster);
        }
    }

    virtual void onCast(Player* caster) {}
    virtual void onExpire(Player* caster) {}
    virtual void onUpdate(Player* caster, float deltaTime) {}

    void update(Player* caster, float deltaTime) {
        if (active) {
            elapsed += deltaTime;
            onUpdate(caster, deltaTime);
            if (elapsed >= duration) {
                active = false;
                onExpire(caster);
                cooldownTimer = cooldown;
            }
        } else {
            if (cooldownTimer > 0) {
                cooldownTimer -= deltaTime;
            }
        }
    }

    bool isActive() const { return active; }
    bool isOnCooldown() const { return cooldownTimer > 0; }
    float getCooldownProgress() const { return cooldownTimer / cooldown; }
};

class DashSpell : public Spell {
private:
    float dashForce = 500.0f;

public:
    DashSpell() : Spell(0.1f, 1.0f) {}

    void onCast(Player* caster) override;
    void onUpdate(Player* caster, float deltaTime) override;
    void onExpire(Player* caster) override;
};

class FireballSpell : public Spell {
private:
    CollisionSystem* collisionSystem;

public:
    FireballSpell(CollisionSystem* colSys) : Spell(0.0f, 0.5f), collisionSystem(colSys) {}

    void onCast(Player* caster) override;
};
