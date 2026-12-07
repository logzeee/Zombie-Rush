#include "zombies/Zombie.h"

#include <cmath>
#include <algorithm>

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "zombies/ZombieTuning.h"

Zombie::Zombie(Vector2 spawn, float baseSpeed, ZombieType kind)
    : position(spawn), type(kind) {
    const int hits = kind == ZombieType::Brute ? 3 : (kind == ZombieType::Walker ? 2 : 1);
    maxHealth = health = ZombieTuning::Health * hits;
    radius = kind == ZombieType::Brute ? 30.0f : (kind == ZombieType::Walker ? 23.0f : 18.0f);
    const float multiplier = kind == ZombieType::Brute ? 0.55f : (kind == ZombieType::Walker ? 0.75f : 1.0f);
    speed = (baseSpeed > 0.0f ? baseSpeed : ZombieTuning::Speed) * multiplier;
}

void Zombie::update(float dt, Vector2 target) {
    if (dead) {
        return;
    }

    hitFlash = std::max(0.0f, hitFlash - dt);
    float dx = target.x - position.x;
    float dy = target.y - position.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    if (distance > 0.001f) facing = std::atan2(dy, dx);
    // Stop close enough for contact with both the player and the test dummy.
    float travel = distance - (radius + 12.0f);
    if (travel > 0.0f && distance > 0.0f) {
        float step = speed * dt;
        if (step > travel) {
            step = travel;
        }
        position.x += dx / distance * step;
        position.y += dy / distance * step;
    }

    const float minX = radius;
    const float maxX = static_cast<float>(Config::ScreenWidth) - radius;
    const float minY = radius;
    const float maxY = static_cast<float>(Config::ScreenHeight) - radius;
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
    return radius;
}

void Zombie::takeDamage(int amount) {
    if (dead || amount <= 0) {
        return;
    }
    hitFlash = 0.12f;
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
    // Character coordinates face upward; rotate toward the player when drawing.
    ALLEGRO_TRANSFORM saved = *al_get_current_transform();
    ALLEGRO_TRANSFORM transform;
    al_identity_transform(&transform);
    al_rotate_transform(&transform, facing + 1.5707963f);
    al_translate_transform(&transform, position.x, position.y);
    al_compose_transform(&transform, &saved);
    al_use_transform(&transform);
    const float r = radius;
    ALLEGRO_COLOR skin = type == ZombieType::Brute ? al_map_rgb(79, 140, 52) :
                         (type == ZombieType::Walker ? al_map_rgb(114, 174, 62) : al_map_rgb(148, 199, 69));
    ALLEGRO_COLOR shirt = type == ZombieType::Brute ? al_map_rgb(104, 66, 108) :
                          (type == ZombieType::Walker ? al_map_rgb(125, 88, 51) : al_map_rgb(106, 111, 116));
    if (hitFlash > 0.0f) skin = shirt = al_map_rgb(255, 245, 218);
    const ALLEGRO_COLOR dark = al_map_rgb(29, 37, 31);
    al_draw_filled_ellipse(0, r * 0.25f, r * 0.76f, r * 0.64f, dark);
    al_draw_filled_rectangle(-r * 0.68f, -r * 0.13f, r * 0.68f, r * 0.60f, shirt);
    for (int side : {-1, 1}) {
        const float x = side * r * 0.70f;
        al_draw_line(x, r * 0.20f, x, -r * 0.48f, skin, r * 0.25f);
        al_draw_filled_circle(x, -r * 0.48f, r * (type == ZombieType::Brute ? 0.25f : 0.18f), skin);
        al_draw_filled_triangle(side * r * 0.12f, r * 0.50f,
                                side * r * 0.60f, r * 0.50f,
                                side * r * 0.40f, r * 0.82f, shirt);
    }
    al_draw_filled_circle(0, -r * 0.25f, r * 0.56f, dark);
    al_draw_filled_circle(0, -r * 0.28f, r * 0.52f, skin);
    const ALLEGRO_COLOR eyes = al_map_rgb(234, 244, 190);
    al_draw_filled_circle(-r * 0.19f, -r * 0.40f, r * 0.085f, eyes);
    al_draw_filled_circle(r * 0.19f, -r * 0.40f, r * 0.085f, eyes);
    al_draw_line(-r * 0.23f, -r * 0.10f, -r * 0.07f, -r * 0.04f, dark, 2);
    al_draw_line(-r * 0.07f, -r * 0.04f, r * 0.07f, -r * 0.12f, dark, 2);
    al_draw_line(r * 0.07f, -r * 0.12f, r * 0.23f, -r * 0.06f, dark, 2);
    al_use_transform(&saved);
    if (health < maxHealth) {
        const float y = position.y - r - 7.0f;
        al_draw_filled_rectangle(position.x - r, y, position.x + r, y + 4, dark);
        al_draw_filled_rectangle(position.x - r, y,
            position.x - r + 2 * r * static_cast<float>(health) / maxHealth, y + 4, al_map_rgb(169, 214, 85));
    }
}

std::vector<Zombie> spawnWave(int count, float speed, int wave) {
    std::vector<Zombie> spawned;
    if (count <= 0) {
        return spawned;
    }

    const float inset = 32.0f;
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
        // Replace regulars rather than increasing the total wave size.
        const int brutes = wave >= 5 ? 3 : (wave >= 4 ? 1 : 0);
        const int walkers = wave >= 5 ? 4 : (wave >= 4 ? 3 : (wave >= 3 ? 2 : 0));
        const ZombieType kind = i < brutes ? ZombieType::Brute :
                                (i < brutes + walkers ? ZombieType::Walker : ZombieType::Runner);
        spawned.emplace_back(position, speed, kind);
    }
    return spawned;
}
