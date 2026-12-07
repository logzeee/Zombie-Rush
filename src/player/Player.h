#pragma once

#include "Vector2.h"
#include "player/CombatTuning.h"
#include "player/InputState.h"

class Player {
public:
    Player();

    void update(float dt, const InputState& input);
    void reset();
    Vector2 getPosition() const;
    float getRadius() const;
    int getHealth() const;
    void takeDamage(int amount);
    Vector2 getAimDirection() const;
    bool shotFired() const;
    float getHeatFraction() const;
    bool isOverheated() const;
    bool heal(int amount);

    void draw() const;

private:
    void updateAim(Vector2 mouse);

    Vector2 position{};
    Vector2 aim{1.0f, 0.0f};
    int health = Combat::MaxHealth;
    float fireCooldown = 0.0f;
    float damageCooldown = 0.0f;
    bool firedThisUpdate = false;
    float heat = 0.0f;
    float timeSinceShot = 0.0f;
    bool overheated = false;
};
