---
name: cpp-game-development
description: Apply C++17 practices for Zombie Rush entity code. Use when writing or changing C++ classes, headers, STL containers, object lifetimes, or gameplay logic in include/ or src/.
---

# C++ Game Development

University-level C++17. Match the code already in `src/main.cpp` and `include/`. Do not add libraries or language features past C++17.

## Practices

- One job per class: `Player`, `Bullet`, `Zombie`, `WaveManager`. No entity-component system, no deep inheritance.
- Store entities by value in `std::vector`. The owner erases dead or inactive objects. Do not `new` or `delete` a zombie or bullet.
- Rule of Zero for those types. If a type owns an Allegro resource, destroy it on every exit path. A tiny RAII holder is enough. Do not build a memory framework.
- Mark query methods `const`. Take `float dt` in seconds. Positions are `Vector2` from `include/Vector2.h`. Do not declare another `Vector2`.
- Read tunables from `Config` in `include/GameConfig.h`. Add a constant there instead of scattering magic numbers.
- `#pragma once` on headers. Include only what the file uses.

## Example

```cpp
void removeDead(std::vector<Zombie>& zombies) {
    zombies.erase(
        std::remove_if(zombies.begin(), zombies.end(),
                       [](const Zombie& zombie) { return zombie.isDead(); }),
        zombies.end());
}
```
