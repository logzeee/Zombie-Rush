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

    timeSinceShot += dt;
    if (overheated || timeSinceShot > Combat::CoolingDelay) {
        heat = std::max(0.0f, heat - Combat::CoolingPerSecond * dt);
        if (heat <= 0.0f) overheated = false;
    }

    firedThisUpdate = false;
    if (input.fire && !overheated && fireCooldown <= 0.0f) {
        fireCooldown = Combat::FireCooldown;
        firedThisUpdate = true;
        timeSinceShot = 0.0f;
        heat = std::min(Combat::MaxHeat, heat + Combat::HeatPerShot);
        if (heat >= Combat::MaxHeat) overheated = true;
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

float Player::getHeatFraction() const {
    return heat / Combat::MaxHeat;
}

bool Player::isOverheated() const {
    return overheated;
}

bool Player::heal(int amount) {
    if (amount <= 0 || health <= 0 || health >= Combat::MaxHealth) return false;
    health += std::min(amount, Combat::MaxHealth - health);
    return true;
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
    ALLEGRO_TRANSFORM saved = *al_get_current_transform();
    ALLEGRO_TRANSFORM transform;
    al_identity_transform(&transform);
    al_rotate_transform(&transform, std::atan2(aim.y, aim.x) + 1.5707963f);
    al_translate_transform(&transform, position.x, position.y);
    al_compose_transform(&transform, &saved);
    al_use_transform(&transform);
    const ALLEGRO_COLOR skin = al_map_rgb(226, 173, 112);
    const ALLEGRO_COLOR shirt = damageCooldown > 0.0f ? al_map_rgb(210, 80, 75) : al_map_rgb(47, 77, 134);
    al_draw_filled_ellipse(0, 3, 15, 12, al_map_rgb(18, 24, 33));
    al_draw_filled_ellipse(0, 2, 14, 11, shirt);
    al_draw_filled_rectangle(-10, 4, -4, 10, al_map_rgb(30, 48, 86));
    al_draw_filled_circle(9, -7, 4, skin);
    al_draw_filled_circle(4, -11, 4, skin);
    // Visible barrel follows the mouse; bullets still use the same aim direction.
    al_draw_filled_rectangle(-3, -27, 3, -10, al_map_rgb(163, 174, 182));
    al_draw_filled_rectangle(-2, -28, 2, -25, al_map_rgb(57, 64, 71));
    al_draw_filled_circle(-2, -4, 9, skin);
    al_draw_filled_pieslice(-2, -5, 9, 3.1415927f, 3.1415927f, al_map_rgb(89, 57, 34));
    al_draw_line(-6, -8, -3, -9, al_map_rgb(34, 28, 24), 2);
    al_draw_line(1, -9, 4, -8, al_map_rgb(34, 28, 24), 2);
    al_use_transform(&saved);

    constexpr float barX = 16.0f;
    constexpr float barY = 32.0f;
    constexpr float barWidth = 200.0f;
    constexpr float barHeight = 14.0f;
    al_draw_filled_rectangle(barX, barY, barX + barWidth, barY + barHeight, al_map_rgb(50, 24, 24));
    float filled = barWidth * (static_cast<float>(health) / static_cast<float>(Combat::MaxHealth));
    if (filled > 0.0f) {
        al_draw_filled_rectangle(barX, barY, barX + filled, barY + barHeight, al_map_rgb(46, 170, 78));
    }

    constexpr float heatY = 66.0f;
    al_draw_filled_rectangle(barX, heatY, barX + barWidth, heatY + 10, al_map_rgb(45, 40, 31));
    const ALLEGRO_COLOR heatColor = overheated ? al_map_rgb(242, 83, 62) :
        (getHeatFraction() > 0.65f ? al_map_rgb(237, 155, 53) : al_map_rgb(223, 193, 74));
    al_draw_filled_rectangle(barX, heatY, barX + barWidth * getHeatFraction(), heatY + 10, heatColor);
}
