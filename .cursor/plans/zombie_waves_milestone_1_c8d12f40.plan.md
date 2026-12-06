---
name: Zombie waves milestone 1
overview: Build Developer B's milestone 1 on the current branch, feature/player-combat, as a standalone zombie_test scene where arrow keys move a dummy, zombies chase it, five waves clear, and the menu, score, victory, and game-over screens work.
todos:
  - id: phase-1-chase
    content: "Phase 1: One zombie chases an arrow-key dummy, with the zombie_test target"
    status: completed
  - id: phase-2-death
    content: "Phase 2: Zombie health, death, and removal when the dummy overlaps and Space is pressed"
    status: completed
  - id: phase-3-waves
    content: "Phase 3: Five waves with counts 3, 5, 7, 10, and 15, advancing only after a spawned wave is empty"
    status: completed
  - id: phase-4-score
    content: "Phase 4: Add 10 points once per removal and draw the wave and score"
    status: completed
  - id: phase-5-screens
    content: "Phase 5: Menu, victory after wave 5, harness game over, and restart"
    status: completed
  - id: phase-6-pr
    content: "Phase 6: Run the zombie_test checklist and open the pull request"
    status: pending
isProject: false
---

# Zombies, waves, score, and screens

Developer B's milestone 1 is implemented on the current branch, `feature/player-combat`, beside Developer A's `player_test`. Do not open a separate `feature/zombie-waves` branch. Milestone 1 in `docs/DEVELOPMENT_PLAN.md` and `docs/TEAM_RESPONSIBILITIES.md`: zombies chase a movable dummy, five waves advance when they are cleared, and the menu, score, victory, and game-over screens show.

Leave `src/main.cpp` and `src/player/` untouched. Build a second target, `zombie_test`, from `tests/zombie_scene.cpp`.

## Decisions for milestone 1

Mention these in the pull request. `CMakeLists.txt` is shared. Leave `include/GameConfig.h` as it is. `Config::WaveCount` is already 5.

- The test loop reads the keyboard and passes a `Vector2` into `Zombie::update(float dt, Vector2 target)`. Zombie and wave code does not poll Allegro events.
- Keep `Zombie` in `src/zombies/`. Keep `WaveManager` and score in `src/progression/`.
- The test scene owns `std::vector<Zombie>`. On integration, `src/game/` takes that collection and reports deaths to the score and wave system.
- Store zombies by value. The scene removes a dead zombie once and adds 10 points at that removal.
- Difficulty for this milestone is the zombie count: 3, 5, 7, 10, 15. One zombie type. One speed.
- Draw the HUD with Allegro's builtin font (`allegro_font-5`). No TTF file and no new asset.
- Link `allegro_primitives-5` for circles. On macOS, link `allegro_main-5` the same way `player_test` does.
- The arrow-key dummy is local to `tests/zombie_scene.cpp`. It is not the `Player` class. Real bullet hits and zombie contact damage wait for the `src/game/` pairing session.

Playtest values, easy to change later. Put them in `src/zombies/ZombieTuning.h` and `src/progression/WaveTuning.h`.

- Dummy speed 240 px/s, radius 14
- Zombie speed 90 px/s, radius 18, health 10
- Points per removal 10
- Wave counts 3, 5, 7, 10, 15

Health 10 matches Developer A's bullet damage of 10, so one future bullet can kill one zombie. That pairing is not part of this scene.

## Files

- `src/zombies/ZombieTuning.h`
- `src/zombies/Zombie.h`, `src/zombies/Zombie.cpp`
- `src/progression/WaveTuning.h`
- `src/progression/WaveManager.h`, `src/progression/WaveManager.cpp`
- `src/progression/Score.h`, `src/progression/Score.cpp`
- `tests/zombie_scene.cpp`
- `CMakeLists.txt` — add the `zombie_test` target and link `allegro_font-5`

Public methods stay compatible with `docs/ARCHITECTURE.md`: `Zombie::update`, `getPosition`, `getRadius`, `takeDamage`, `isDead`; `WaveManager::currentWave`, `allWavesComplete`. Add drawing methods and a way for the scene to start the next wave after the current one is cleared.

```mermaid
flowchart LR
  Keys[Arrow keys] --> Dummy[dummy Vector2]
  Dummy --> Zombie[Zombie update]
  Space[Space on overlap] --> Zombie
  Zombie --> Remove[remove dead once]
  Remove --> Score[plus 10]
  Remove --> Waves[WaveManager]
  Waves --> Victory[victory after wave 5]
  Menu[Enter on menu] --> Waves
```

## Phase 1 — One zombie chases the dummy

Add `Zombie` and the `zombie_test` target. Arrow keys move a yellow circle. Clamp it inside 1000×700 using its radius. Normalize diagonal movement so it is no faster than straight movement.

`Zombie::update` moves toward the supplied `Vector2` with `dt`. Stop stepping when the centers are closer than the two radii, so the zombie does not jitter on top of the dummy. Clamp the zombie inside the arena. Draw it as a filled circle.

Spawn that one zombie at the left edge, inside the arena.

**Done when:** the zombie follows the dummy in every direction, both shapes stay inside the border, and diagonal dummy movement is no faster than straight movement.

## Phase 2 — Health, death, and removal

`takeDamage(int amount)` lowers health and sets the zombie dead at 0. Health never goes below 0. A second hit on a dead zombie does nothing. `isDead()` stays true until the scene erases the object.

Space is handled in the test scene, not inside `Zombie`. If the dummy circle overlaps a zombie, Space calls `takeDamage(10)`. One press kills the milestone-1 zombie.

Erase dead zombies after the update pass. Do not erase while a range-for loop is using the vector.

**Done when:** overlap plus Space removes the zombie, a miss does not, and pressing Space twice does not crash on an empty list.

## Phase 3 — Five waves

`WaveManager` starts with no active wave. Enter from the play state calls a start method that spawns wave 1. Counts are 3, 5, 7, 10, then 15.

Spawn on the arena edges, inset by the zombie radius, spread across the borders. Spawning is a function in `src/zombies/`, called by the scene.

Advance only when the current wave has spawned and the vector is empty. An empty vector before the first spawn must not skip to wave 2. Clearing wave 5 sets `allWavesComplete()` and does not spawn wave 6.

**Done when:** each count appears in order, a wave starts only after the previous one is gone, and wave 5 does not create another wave.

## Phase 4 — Score and HUD

`Score` starts at 0. When the scene removes a dead zombie, add 10 once. `takeDamage` does not add points.

Init `al_init_font_addon()` and draw with `al_create_builtin_font()`. Show the wave as `1/5` and the score. Destroy the font on every exit path.

**Done when:** each kill raises the score by 10, a zombie removed once cannot score again, and the wave number matches `currentWave()`.

## Phase 5 — Menu, victory, game over, restart

States are `MENU`, `PLAYING`, `VICTORY`, and `GAME_OVER`.

- Menu: "Enter to start". Enter spawns wave 1 and switches to `PLAYING`.
- Playing: chase, Space to damage, HUD visible.
- Victory: only after wave 5 is cleared. Show the final score.
- Game over: the harness key L switches to `GAME_OVER` and shows the score. This scene does not own player health, so L only proves the screen. Real contact damage is the later integration.
- Enter on victory or game over returns to the menu. Score, wave, and the zombie list reset. Leftover zombies are gone.

**Done when:** Enter starts a run, clearing wave 5 shows victory and does not start wave 6, L shows game over, and Enter from either ending returns a clean menu.

## Phase 6 — Check and pull request

Run `./build/zombie_test` and check:

1. Start from the menu.
2. Move the dummy in every direction, including along the edges.
3. Damage an overlapping zombie with Space. Score increases by 10 once.
4. Clear wave 1. Wave 2 starts with 5 zombies.
5. Press L and restart. Score and wave reset, and no old zombies remain.
6. Clear all five waves. Victory shows. Wave 6 does not start.

The pull request lists any new `CMake` modules and the public `Zombie`, `WaveManager`, and `Score` methods. Do not edit `src/player/`, bullets, or player health. Sprites, animation, and sound stay out of this branch.
