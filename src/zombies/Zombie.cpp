#include "zombies/Zombie.h"

#include <cmath>

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "zombies/ZombieTuning.h"

Zombie::Zombie(Vector2 spawn, float speed)
    : position(spawn), health(ZombieTuning::Health), speed(speed > 0.0f ? speed : ZombieTuning::Speed) {}

void Zombie::update(float dt, Vector2 target) {
    if (dead) {
        return;
    }

    float dx = target.x - position.x;
    float dy = target.y - position.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    float travel = distance - ZombieTuning::StopDistance;
    if (travel > 0.0f && distance > 0.0f) {
        float step = speed * dt;
        if (step > travel) {
            step = travel;
        }
        position.x += dx / distance * step;
        position.y += dy / distance * step;
    }

    const float minX = ZombieTuning::Radius;
    const float maxX = static_cast<float>(Config::ScreenWidth) - ZombieTuning::Radius;
    const float minY = ZombieTuning::Radius;
    const float maxY = static_cast<float>(Config::ScreenHeight) - ZombieTuning::Radius;
    if (position.x < minX) {
        position.x = minX;
    } else if (position.x > maxX) {
        position.x = maxX;
    }
    if (position.y < minY) {
        position.y = minY;
    } else if (position.y > maxY) {
        position.y = maxY;
    }
}

Vector2 Zombie::getPosition() const {
    return position;
}

float Zombie::getRadius() const {
    return ZombieTuning::Radius;
}

void Zombie::takeDamage(int amount) {
    if (dead || amount <= 0) {
        return;
    }
    health -= amount;
    if (health <= 0) {
        health = 0;
        dead = true;
    }
}

bool Zombie::isDead() const {
    return dead;
}

void Zombie::draw() const {
    if (dead) {
        return;
    }
    al_draw_filled_circle(position.x, position.y, ZombieTuning::Radius, al_map_rgb(36, 140, 72));
}

std::vector<Zombie> spawnWave(int count, float speed) {
    std::vector<Zombie> spawned;
    if (count <= 0) {
        return spawned;
    }

    const float inset = ZombieTuning::Radius;
    const float left = inset;
    const float right = static_cast<float>(Config::ScreenWidth) - inset;
    const float top = inset;
    const float bottom = static_cast<float>(Config::ScreenHeight) - inset;
    const float innerWidth = right - left;
    const float innerHeight = bottom - top;
    const float perimeter = 2.0f * (innerWidth + innerHeight);

    spawned.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        float distance = (static_cast<float>(i) + 0.5f) / static_cast<float>(count) * perimeter;
        Vector2 position{left, top};
        if (distance < innerWidth) {
            position = {left + distance, top};
        } else if (distance < innerWidth + innerHeight) {
            position = {right, top + (distance - innerWidth)};
        } else if (distance < innerWidth + innerHeight + innerWidth) {
            position = {right - (distance - innerWidth - innerHeight), bottom};
        } else {
            float alongLeft = distance - innerWidth - innerHeight - innerWidth;
            position = {left, bottom - alongLeft};
        }
        spawned.emplace_back(position, speed);
    }
    return spawned;
}
