#pragma once

#include <vector>

#include "Vector2.h"
#include "zombies/ZombieTuning.h"

class Zombie {
public:
    explicit Zombie(Vector2 spawn);

    void update(float dt, Vector2 target);
    Vector2 getPosition() const;
    float getRadius() const;
    void takeDamage(int amount);
    bool isDead() const;

    void draw() const;

private:
    Vector2 position{};
    int health = ZombieTuning::Health;
    bool dead = false;
};

std::vector<Zombie> spawnWave(int count);
