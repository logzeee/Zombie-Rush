#pragma once

namespace ZombieTuning {
    constexpr float Speed = 90.0f;
    constexpr float Radius = 18.0f;
    constexpr int Health = 10;
    constexpr int HitDamage = 10;
    // Zombie radius plus the test dummy radius, so pursuit stops when the circles touch.
    constexpr float StopDistance = 32.0f;
}
