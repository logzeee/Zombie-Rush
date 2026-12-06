---
name: Milestone 3 finish game
overview: On feature/player-combat, finish zombie_rush so all five waves get harder, victory happens only after wave 5, the HUD is readable, restarts stay clean under heavy fire, and a new player can reach a win or a loss from the menu.
todos:
  - id: phase-1-ramp
    content: "Phase 1: Keep the five wave counts and add a per-wave speed ramp"
    status: completed
  - id: phase-2-victory
    content: "Phase 2: Confirm victory only after wave 5, and death on any wave stays game over"
    status: completed
  - id: phase-3-readable
    content: "Phase 3: Make wave, score, health, and the menu controls readable"
    status: completed
  - id: phase-4-stress
    content: "Phase 4: Hold fire through a crowded wave and restart from mid-wave, game over, and victory"
    status: pending
  - id: phase-5-build
    content: "Phase 5: Clean-build zombie_rush on this Mac and record the same steps for the other computer"
    status: completed
  - id: phase-6-play
    content: "Phase 6: Play from the menu to a victory and from the menu to a loss"
    status: pending
isProject: false
---

# Milestone 3 — finish the game

Continue on `feature/player-combat`. Milestone 3 in `docs/DEVELOPMENT_PLAN.md` is done when a new player can go from the menu to a win or a loss.

`zombie_rush` already starts at the menu, runs waves of 3, 5, 7, 10, and 15, shows health, score, and wave, scores each kill once, takes contact damage, restarts with Enter, and shows victory after wave 5. Do not rebuild those paths. Sprites, sound, animation, and a balance pass are milestone 4.

## Already in place

- `WaveManager` advances with `onWaveCleared()` and sets `allWavesComplete()` only when the cleared wave is `Config::WaveCount` (5).
- `Game` spawns the next wave, or switches to victory, only after the live zombie list is empty.
- Health at 0 is checked before the wave-clear check, so a death does not also count as victory.
- `Player::reset()`, `Score::reset()`, and `WaveManager::reset()` run together in `startRun()`.

## Decisions

- One zombie type. One weapon. Counts stay 3, 5, 7, 10, 15. Health stays 10, so one bullet still kills.
- The new difficulty is speed. Put one speed per wave in `src/progression/WaveTuning.h` and pass it into the zombie at spawn. Suggested speeds: 70, 90, 110, 130, 150 px/s. `ZombieTuning::Speed` remains the fallback only if a spawn forgets the wave speed.
- `Zombie::update` keeps the `Vector2` target argument from `docs/ARCHITECTURE.md`. Store the speed on the zombie. Do not poll Allegro from `Zombie`.
- Victory stays the screen that already appears when `allWavesComplete()` is true. Do not show it after wave 4, and do not spawn wave 6.
- Keep circles, the builtin font, and the health bar. Raise the text scale or move a label only if wave, score, or health is hard to read. Add the controls to the menu in that same font: WASD, mouse aim, click to shoot, Enter to start.
- Fix repeated shooting and crowded waves only where the current loop drops a point, hits twice, or crashes. Do not add a new collision system.
- A clean build is `rm -rf build && cmake -S . -B build && cmake --build build`. This Mac can run that. The other computer uses the same commands after its own Allegro install. Leave the Windows link block as it is. Do not claim that machine ran unless it did.

## Files

- `src/progression/WaveTuning.h` — per-wave speeds next to the counts
- `src/zombies/Zombie.h`, `src/zombies/Zombie.cpp` — speed chosen at spawn
- `src/game/Game.cpp` — menu controls, and any restart or overlap bug found in phase 4
- `docs/DEVELOPMENT_PLAN.md` — check the milestone 3 boxes only after the play in phase 6

```mermaid
flowchart TD
  Menu[Menu with controls] --> Wave1[Wave 1 at 70 px/s]
  Wave1 --> Wave5[Wave 5 at 150 px/s]
  Wave5 --> Victory[Victory only after wave 5]
  Wave1 --> Death[Health at 0]
  Death --> Restart[Enter restores the run]
  Victory --> Restart
```

## Phase 1 — Speed ramp

Add `WaveTuning::Speeds` for waves 1 through 5. `spawnWave` takes the count and the speed for the current wave. Each zombie moves at that speed. Later waves are not a new enemy type.

**Done when:** wave 1 zombies are slower than wave 5 zombies, and the counts are still 3, 5, 7, 10, 15.

## Phase 2 — Victory only after wave 5

Play or trace these cases. Change code only if one of them fails.

- Clearing wave 4 starts wave 5. It does not show victory.
- Clearing wave 5 shows victory and does not spawn another wave.
- Dying on wave 5 shows game over, including the frame that also removes the last zombie.
- Enter from victory and from game over both call `startRun()`.

**Done when:** those four cases hold.

## Phase 3 — Readable HUD and menu

A new player needs to see the wave, the score, and the health bar at the same time, and needs to know how to move and shoot before the first wave.

Keep the health bar on the left. Keep the wave and score to its right. If the builtin font is too small, increase `TextScale`. On the menu, draw the control lines under "Enter to start".

**Done when:** wave, score, and health can be read together, and the menu states WASD, mouse aim, and click to shoot.

## Phase 4 — Crowds and restart

Hold the fire button through wave 5. Each bullet may kill only the first living zombie it overlaps. Each removed zombie adds 10 points once.

Restart with Enter from the middle of a wave, from game over, and from victory. The next run starts at wave 1 with health 100, score 0, and no bullets or zombies left from the previous run.

**Done when:** a held shot and 15 zombies do not crash or double-score, and all three restarts come back clean.

## Phase 5 — Clean build

On this Mac, delete `build/`, configure, and build `zombie_rush`, `player_test`, and `zombie_test`. Launch `./build/zombie_rush` and reach the menu.

Write the same three commands for the other computer. If that computer is not available, say it was not run.

**Done when:** a fresh build on this Mac opens the menu.

## Phase 6 — Play to a win and a loss

From `./build/zombie_rush`:

1. Enter, move, aim, and fire.
2. Kill one zombie. The score rises by 10 once.
3. Touch a zombie. Health drops, then the cooldown holds.
4. Clear a wave. The next wave is faster and has the next count.
5. Die and press Enter. Health, score, and wave reset.
6. Clear wave 5. Victory shows. Wave 6 does not start.

Then mark the milestone 3 boxes in `docs/DEVELOPMENT_PLAN.md`. Leave sprites, sound, and extra balance for milestone 4.
