# Zombie Rush

C++17 top-down arcade game. Allegro 5, CMake, two developers. `docs/` is the source of truth for interfaces, ownership, milestones, and Git workflow. Read it before changing shared code.

## Layout

- `include/` — shared types (`Vector2`, `Config`). Both developers review changes here.
- `src/game/` — integration and game state. Pair on this directory; do not both edit it at once.
- `src/player/` — Developer A: WASD movement, mouse aim, bullets, player health.
- `src/zombies/` and `src/progression/` — Developer B: spawning, pursuit, waves, score, menu, victory, and game-over.
- `assets/` — project assets. `tests/` — optional stand-alone scenes.
- Positions are pixels. `dt` is seconds.
- The game loop owns Allegro events. Feature classes do not poll Allegro on their own.
- `Game` owns the live zombie and bullet collections. Circle collisions. No `new`/`delete` per zombie or bullet.
- Do not rename a public method another module uses without updating `docs/ARCHITECTURE.md` and telling the other developer.

## Build

```bash
cmake -S . -B build
cmake --build build
./build/zombie_rush
```

Allegro is found with pkg-config. Confirm the link step on Windows before changing `CMakeLists.txt`.

## Skills

Whatever skill you add in `.claude`, add it in `.cursor`, and vice versa.
