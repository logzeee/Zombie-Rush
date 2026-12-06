#pragma once

#include <vector>

#include "Vector2.h"
#include "zombies/ZombieTuning.h"

class Zombie {
public:
    Zombie(Vector2 spawn, float speed);

    void update(float dt, Vector2 target);
    Vector2 getPosition() const;
    float getRadius() const;
    void takeDamage(int amount);
    bool isDead() const;

    void draw() const;

private:
    Vector2 position{};
    int health = ZombieTuning::Health;
    float speed = ZombieTuning::Speed;
    bool dead = false;
};

std::vector<Zombie> spawnWave(int count, float speed);
