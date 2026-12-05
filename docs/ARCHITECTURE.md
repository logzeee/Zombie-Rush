# Architecture and Shared Interfaces

This is an **interface agreement**, not finished implementation. Decide any changes together before coding against them.

## Suggested folder structure

```text
ZombieRush/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── TEAM_RESPONSIBILITIES.md
│   ├── ARCHITECTURE.md
│   ├── DEVELOPMENT_PLAN.md
│   ├── SETUP_AND_WORKFLOW.md
│   └── AI_USAGE_LOG.md
├── include/
│   ├── Vector2.h
│   └── GameConfig.h
├── src/
│   ├── main.cpp
│   ├── game/          # integration / game state
│   ├── player/        # Developer A
│   ├── zombies/       # Developer B
│   └── progression/   # Developer B
├── assets/
└── tests/             # optional stand-alone test scenes
```

## Shared data types

Put these types in shared headers; avoid separately defining different `Vector2` structs.

```cpp
// include/Vector2.h
#pragma once
struct Vector2 { float x = 0.0f; float y = 0.0f; };
```

```cpp
// include/GameConfig.h
#pragma once
namespace Config {
    constexpr int ScreenWidth = 1000;
    constexpr int ScreenHeight = 700;
    constexpr int TargetFPS = 60;
    constexpr int WaveCount = 5;
}
```

## Agreed public methods (proposed)

These are **sample contracts to implement**, not complete headers. You can add constructors and drawing methods as needed. All positions use pixels; `dt` is in seconds.

```cpp
class Player {
public:
    void update(float dt /* and input state */);
    Vector2 getPosition() const;
    float getRadius() const;
    int getHealth() const;
    void takeDamage(int amount);
};

class Bullet {
public:
    void update(float dt);
    Vector2 getPosition() const;
    float getRadius() const;
    int getDamage() const;
    bool isActive() const;
};

class Zombie {
public:
    void update(float dt, Vector2 playerPosition);
    Vector2 getPosition() const;
    float getRadius() const;
    void takeDamage(int amount);
    bool isDead() const;
};

class WaveManager {
public:
    int currentWave() const;
    bool allWavesComplete() const;
    // Integrator calls a method to start waves once all zombies are cleared.
};
```

Decide together whether `update()` reads a shared `InputState` or gets arguments directly. Avoid having feature classes independently poll Allegro events. The main game loop should own event processing.

## Collision and ownership rules

- Begin with **circle collisions**: objects overlap when distance between centers is less than the sum of radii.
- `Game` owns the live collections of zombies and bullets (e.g. `std::vector<Zombie>` and `std::vector<Bullet>`); feature classes implement their behavior.
- When a bullet hits a zombie, apply bullet damage and deactivate that bullet so it cannot hit twice.
- When a zombie dies, remove it once and add points **once**.
- Zombie contact damages player with a short invulnerability cooldown to avoid losing all health in a single second.
- When all zombies in a wave are eliminated, trigger the next wave; completing wave 5 triggers victory.
- Avoid manually allocating every zombie or bullet with `new`/`delete`.

## Game states

```text
MENU → PLAYING → VICTORY
             ↘ GAME_OVER
```

Restarting returns the game to its initial health, score, and wave. Pausing is optional.

## Independent test harnesses

- Developer A: draw a dummy stationary circle and verify movement, aiming, shooting, and hit detection.
- Developer B: use a dummy `Vector2` target controlled by arrow keys and verify pursuit, spawning, wave changes, and score tracking.
- Integration: replace dummy targets with the real player and zombies as soon as a basic version of each module runs.
