---
name: gameplay-testing
description: Manually test Zombie Rush movement, shooting, collisions, zombies, health, score, waves, victory, game over, and restart. Use when verifying gameplay, finishing a feature, or checking a merge.
---

# Gameplay Testing

There is no automated test suite. Testing means running `./build/zombie_rush` and checking behavior. Do not claim a check passed unless that run happened.

Build first:

```bash
cmake -S . -B build
cmake --build build
```

## Smoke test

From `docs/DEVELOPMENT_PLAN.md`:

1. Launch and start from the menu.
2. Move in all four directions. Aim with the mouse and fire. Confirm the shot cooldown.
3. Kill a zombie. Score increases once, not twice.
4. Touch a zombie. Health drops, then the invulnerability cooldown prevents instant death.
5. Clear the wave. The next wave starts. Starting counts are 3, 5, 7, 10, 15.
6. Lose and restart. Health, score, and wave return to the start. Leftover bullets and zombies are gone.
7. Clear wave 5. Victory shows. Wave 6 does not start.

## Edge cases

- Two bullets hit one zombie in the same update: damage applies, the zombie dies once, and each bullet deactivates.
- A bullet and a zombie touch the player in the same update: resolve bullet hits before contact damage, and keep that order.
- Restart during a wave, during game over, and during victory.
- The player is held against the arena edge while a zombie overlaps that edge.
- An empty zombie list must not skip a wave that has not spawned yet.

Developer A can check movement, aim, shots, and dummy-target hits without zombies. Developer B can check pursuit, waves, and score with a dummy `Vector2` target. Say which harness was run.
