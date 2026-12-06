#include "player/Bullet.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "player/CombatTuning.h"

Bullet::Bullet(Vector2 origin, Vector2 direction)
    : position(origin),
      velocity{direction.x * Combat::BulletSpeed, direction.y * Combat::BulletSpeed},
      lifetime(Combat::BulletLifetime) {}

void Bullet::update(float dt) {
    if (!active) {
        return;
    }

    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
    lifetime -= dt;
    if (lifetime <= 0.0f || position.x < 0.0f || position.y < 0.0f ||
        position.x > static_cast<float>(Config::ScreenWidth) ||
        position.y > static_cast<float>(Config::ScreenHeight)) {
        active = false;
    }
}

Vector2 Bullet::getPosition() const {
    return position;
}

float Bullet::getRadius() const {
    return Combat::BulletRadius;
}

int Bullet::getDamage() const {
    return Combat::BulletDamage;
}

bool Bullet::isActive() const {
    return active;
}

void Bullet::deactivate() {
    active = false;
}

void Bullet::draw() const {
    if (!active) {
        return;
    }
    al_draw_filled_circle(position.x, position.y, Combat::BulletRadius, al_map_rgb(255, 214, 64));
}
