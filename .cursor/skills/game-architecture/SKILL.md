---
name: game-architecture
description: Keep Zombie Rush modules independent and aligned with docs/ARCHITECTURE.md and docs/TEAM_RESPONSIBILITIES.md. Use when adding classes, collisions, waves, shared headers, or integration in src/game/.
---

# Game Architecture

Read `docs/ARCHITECTURE.md` and `docs/TEAM_RESPONSIBILITIES.md` before changing an interface. Those files win over a new design.

## Boundaries

- Developer A owns `src/player/` (movement, aim, bullets, player health). Developer B owns `src/zombies/` and `src/progression/` (spawn, pursuit, waves, score, menu, victory, game over).
- Do not edit the other owner's module unless this change is the integration. Shared edits belong in `include/` or `src/game/`. Both developers review `include/`, `src/game/`, and `CMakeLists.txt`.
- `src/game/` owns `std::vector<Zombie>` and `std::vector<Bullet>`, resolves cross-system collisions, and reports deaths to the wave and score system.
- No circular includes. Player code does not include wave or menu headers. Zombie code does not include gun or player-health internals. Pass `Vector2` and plain values across the boundary.

## Contracts

Keep the methods in `docs/ARCHITECTURE.md`: `getPosition`, `getRadius`, `takeDamage`, `isDead`, `isActive`, `currentWave`, `allWavesComplete`. Add drawing methods as needed. Do not rename a method another module calls without updating that doc first.

- Circle overlap: distance between centers is less than the sum of radii.
- A bullet that hits applies its damage once, then becomes inactive.
- A zombie death adds points once. The starting value is 10.
- Zombie contact damages the player, then a short invulnerability cooldown.
- States are `MENU`, `PLAYING`, `VICTORY`, and `GAME_OVER`. Restart restores health, score, and wave.
- Scope stays one arena, one zombie type, one weapon, and five waves. Starting zombie counts are 3, 5, 7, 10, 15.
