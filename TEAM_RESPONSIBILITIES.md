# Team Responsibilities

## Principle

Each person should be able to **build and test their own module without waiting for the other person**. Agree on method signatures and data formats before implementation. Use temporary player/zombie placeholders during independent testing.

## Developer A — Player and combat

**Owns:** `src/player/` and the player/combat-related headers.

- Player movement within the arena (WASD)
- Mouse aiming and bullet firing (with cooldown)
- Bullet position, speed, lifespan, and rendering
- Player health, taking damage, and brief damage cooldown
- Player rendering and optional animation
- Bullet-to-zombie collision checks (using shared collision helpers)

**Deliverable:** A standalone test scene with a moving player that shoots at dummy targets and can receive test damage.

**Does not own:** zombie spawning, enemy AI, waves, score rules, or menus.

## Developer B — Zombies and progression

**Owns:** `src/zombies/` and `src/progression/`.

- Zombie spawning and pursuit of a supplied target position
- Zombie health, taking damage, and death state
- Zombie rendering and optional animation
- Five-wave progression and difficulty increase
- Score tracking when zombies are eliminated
- Start, victory, and game-over screens; score/wave HUD

**Deliverable:** A standalone test scene where zombies chase a movable dummy target and five waves advance when enemies are cleared.

**Does not own:** player controls, gun/bullet behavior, or player health internals.

## Shared tasks (short pairing sessions)

- Initial Allegro/CMake setup and compiling on both computers
- Agreeing on constants and interfaces in `include/`
- Main game loop / `src/game/` integration (alternate who drives changes)
- Connecting bullet hits to zombie damage and zombie contacts to player damage
- Balancing difficulty, testing, README, and presentation

## Integration boundaries

- Developer A **provides** the player's position, hit radius, health/damage methods, and bullets.
- Developer B **provides** zombies with position, radius, health/death methods, and wave/score state.
- `Game` combines modules: it resolves cross-system collisions and tells the score/wave system about zombie deaths.
- Neither teammate directly edits the other's feature implementation without discussing it.

## Practical check-ins

- Share build status and a screenshot/short demo when finishing a feature.
- Merge small, working changes rather than one huge final merge.
- If an API needs changing, update `ARCHITECTURE.md` and notify the other person first.
