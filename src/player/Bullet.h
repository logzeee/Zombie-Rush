#pragma once

#include "Vector2.h"
#include "player/CombatTuning.h"

class Bullet {
public:
    Bullet(Vector2 origin, Vector2 direction);

    void update(float dt);
    Vector2 getPosition() const;
    float getRadius() const;
    int getDamage() const;
    bool isActive() const;
    void deactivate();

    void draw() const;

private:
    Vector2 position{};
    Vector2 velocity{};
    float lifetime = Combat::BulletLifetime;
    bool active = true;
};
