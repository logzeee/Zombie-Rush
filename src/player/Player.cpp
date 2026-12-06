#include "player/Player.h"

#include <algorithm>
#include <cmath>

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "player/CombatTuning.h"

Player::Player()
    : position{static_cast<float>(Config::ScreenWidth) * 0.5f,
               static_cast<float>(Config::ScreenHeight) * 0.5f},
      health(Combat::MaxHealth) {}

void Player::reset() {
    *this = Player();
}

void Player::update(float dt, const InputState& input) {
    float x = 0.0f;
    float y = 0.0f;
    if (input.moveLeft) {
        x -= 1.0f;
    }
    if (input.moveRight) {
        x += 1.0f;
    }
    if (input.moveUp) {
        y -= 1.0f;
    }
    if (input.moveDown) {
        y += 1.0f;
    }

    float length = std::sqrt(x * x + y * y);
    if (length > 0.0f) {
        x /= length;
        y /= length;
        position.x += x * Combat::PlayerSpeed * dt;
        position.y += y * Combat::PlayerSpeed * dt;
    }

    const float minX = Combat::PlayerRadius;
    const float maxX = static_cast<float>(Config::ScreenWidth) - Combat::PlayerRadius;
    const float minY = Combat::PlayerRadius;
    const float maxY = static_cast<float>(Config::ScreenHeight) - Combat::PlayerRadius;
    position.x = std::clamp(position.x, minX, maxX);
    position.y = std::clamp(position.y, minY, maxY);

    updateAim(input.mouse);

    if (fireCooldown > 0.0f) {
        fireCooldown -= dt;
    }
    if (damageCooldown > 0.0f) {
        damageCooldown -= dt;
    }

    firedThisUpdate = false;
    if (input.fire && fireCooldown <= 0.0f) {
        fireCooldown = Combat::FireCooldown;
        firedThisUpdate = true;
    }
}

Vector2 Player::getPosition() const {
    return position;
}

float Player::getRadius() const {
    return Combat::PlayerRadius;
}

int Player::getHealth() const {
    return health;
}

void Player::takeDamage(int amount) {
    if (amount <= 0 || health <= 0 || damageCooldown > 0.0f) {
        return;
    }
    health -= amount;
    if (health < 0) {
        health = 0;
    }
    damageCooldown = Combat::DamageCooldown;
}

Vector2 Player::getAimDirection() const {
    return aim;
}

bool Player::shotFired() const {
    return firedThisUpdate;
}

void Player::updateAim(Vector2 mouse) {
    float dx = mouse.x - position.x;
    float dy = mouse.y - position.y;
    float length = std::sqrt(dx * dx + dy * dy);
    if (length > 0.001f) {
        aim.x = dx / length;
        aim.y = dy / length;
    }
}

void Player::draw() const {
    ALLEGRO_COLOR body = damageCooldown > 0.0f ? al_map_rgb(230, 90, 90) : al_map_rgb(70, 190, 235);
    al_draw_filled_circle(position.x, position.y, Combat::PlayerRadius, body);

    float endX = position.x + aim.x * Combat::AimLength;
    float endY = position.y + aim.y * Combat::AimLength;
    al_draw_line(position.x, position.y, endX, endY, al_map_rgb(255, 220, 90), 2.0f);

    constexpr float barX = 16.0f;
    constexpr float barY = 16.0f;
    constexpr float barWidth = 200.0f;
    constexpr float barHeight = 14.0f;
    al_draw_filled_rectangle(barX, barY, barX + barWidth, barY + barHeight, al_map_rgb(50, 24, 24));
    float filled = barWidth * (static_cast<float>(health) / static_cast<float>(Combat::MaxHealth));
    if (filled > 0.0f) {
        al_draw_filled_rectangle(barX, barY, barX + filled, barY + barHeight, al_map_rgb(46, 170, 78));
    }
}
