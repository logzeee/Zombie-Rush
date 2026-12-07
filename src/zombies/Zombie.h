#pragma once

#include <vector>

#include "Vector2.h"
#include "zombies/ZombieTuning.h"

enum class ZombieType { Runner, Walker, Brute };

class Zombie {
public:
    Zombie(Vector2 spawn, float speed, ZombieType type = ZombieType::Runner);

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
    ZombieType type = ZombieType::Runner;
    int maxHealth = ZombieTuning::Health;
    float radius = ZombieTuning::Radius;
    float facing = 0.0f;
    float hitFlash = 0.0f;
};

std::vector<Zombie> spawnWave(int count, float speed, int wave = 1);
