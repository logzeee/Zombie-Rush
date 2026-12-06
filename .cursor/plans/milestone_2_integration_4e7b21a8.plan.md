---
name: Milestone 2 integration
overview: On feature/player-combat, combine the player, bullets, and zombies into zombie_rush so one wave can be played, bullet hits score once, zombie contact hurts the player, and game over restarts cleanly.
todos:
  - id: phase-1-arena
    content: "Phase 1: src/game loop in zombie_rush with the real player, bullets, and wave-1 zombies"
    status: completed
  - id: phase-2-hits
    content: "Phase 2: Bullet hits damage a zombie once, remove it, and add 10 points once"
    status: completed
  - id: phase-3-contact
    content: "Phase 3: Zombie contact calls takeDamage, and health at 0 opens game over"
    status: completed
  - id: phase-4-restart
    content: "Phase 4: Clearing wave 1 advances, and restart restores health, score, wave, bullets, and zombies"
    status: completed
  - id: phase-5-check
    content: "Phase 5: Play wave 1 to a clear and to a game over, then restart"
    status: pending
isProject: false
---

# Milestone 2 — one playable wave

Continue on `feature/player-combat`. Milestone 2 in `docs/DEVELOPMENT_PLAN.md` is the first integrated build: one arena, bullet hits, zombie contact, points once per kill, wave 1 clearing, and game over with restart.

`player_test` and `zombie_test` stay as module harnesses. The playable game is `zombie_rush`. `src/game/` owns the collections and the cross-system collisions. `src/player/`, `src/zombies/`, and `src/progression/` keep their own behavior.

## Decisions

- The loop in `src/game/` reads Allegro input, fills `InputState`, and passes `dt` plus the player position into the modules. Feature classes still do not poll events.
- `Game` owns `std::vector<Bullet>` and `std::vector<Zombie>`.
- Put one circle test in `include/Collision.h` and use it for both hit checks. Overlap means the distance between centers is less than the sum of the radii.
- Each frame, resolve bullet hits before zombie contact.
- A bullet that hits a living zombie calls `takeDamage(bullet.getDamage())` and then `deactivate()`. It cannot damage a second zombie.
- Remove each dead zombie once. Add `WaveTuning::PointsPerKill` (10) at that removal. `takeDamage` does not add points.
- Zombie contact calls `Player::takeDamage`. The existing 0.5 second cooldown stays inside `Player`.
- Health at 0 switches to game over. Enter from game over starts a new run: full health, score 0, wave 1, and no leftover bullets or zombies.
- Add `Player::reset()` for that restart. That is the one `src/player/` change. It restores the center position, health 100, both cooldowns, and the default aim.
- Wave 1 spawns 3 zombies through the existing `WaveManager` and `spawnWave`. Clearing it uses `onWaveCleared()`, which already moves to wave 2. The milestone is done when wave 1 can be cleared and when a death can be restarted. Beating all five waves is milestone 3.
- Draw the player's health bar as it is. Draw the wave and score to the right of it so the two readouts do not cover each other. Use the builtin font already linked for `zombie_test`.
- `zombie_rush` links `allegro_primitives-5`, `allegro_font-5`, and, on macOS, `allegro_main-5`.

`ZombieTuning::StopDistance` is 32, which was the dummy radius plus the zombie radius. The player radius is 16, so the combined radii are 34. A zombie that stops at 32 still overlaps the player. In the contact phase, confirm a resting zombie still counts as a touch.

## Files

- `include/Collision.h`
- `src/game/Game.h`, `src/game/Game.cpp`
- `src/player/Player.h`, `src/player/Player.cpp` — `reset()` only
- `src/main.cpp` — create the display, timer, queue, and font, then run `Game`
- `CMakeLists.txt` — `zombie_rush` compiles `src/game`, `src/player`, `src/zombies`, and `src/progression`

```mermaid
flowchart TD
  Menu[Enter on menu] --> Play[Playing]
  Play --> Player[Player update and bullets]
  Player --> Hits[bullet hits then deactivate]
  Hits --> Score[remove dead zombie and add 10]
  Score --> Contact[zombie contact takeDamage]
  Contact --> Down{health is 0}
  Down -->|yes| Over[Game over]
  Down -->|no| Clear{wave 1 empty}
  Clear -->|yes| Next[onWaveCleared]
  Over --> Restart[Enter restores the run]
```

## Phase 1 — One arena

`Game` starts on a menu. Enter calls `WaveManager::start()`, spawns wave 1, and constructs a fresh `Player`. WASD moves, the mouse aims, and the left click fires. Bullets use the same spawn point and cooldown as `player_test`. Zombies chase `getPosition()`.

No damage yet. The window is `./build/zombie_rush`.

**Done when:** the player can move and shoot while the three wave-1 zombies follow, and the menu is gone only after Enter.

## Phase 2 — Bullet hits and score

For each active bullet, find the first living zombie whose circle overlaps it. Apply `getDamage()`, deactivate that bullet, and stop checking it. After the pass, erase inactive bullets and dead zombies. Each removal adds 10 points once.

**Done when:** one shot kills one zombie, the score rises by 10, a second bullet does not score that zombie again, and a miss leaves the score unchanged.

## Phase 3 — Contact and game over

After the bullet pass, every living zombie that overlaps the player calls `takeDamage`. The cooldown already ignores extra hits for 0.5 seconds. At health 0, switch to game over, stop spawning, and clear the live bullets and zombies so they are not drawn behind the message.

**Done when:** touching a zombie drops the health bar by 10, holding contact does not empty the bar in one second, and reaching 0 shows game over.

## Phase 4 — Wave 1 clear and restart

If the zombie list is empty and wave 1 was spawned, call `onWaveCleared()`. Wave 2 may spawn. That is the existing manager. Do not add wave 6.

Enter on game over calls `Player::reset()`, `Score::reset()`, `WaveManager::reset()`, then starts wave 1 again.

**Done when:** killing all three wave-1 zombies leaves score 30 and starts the next wave, and Enter after death returns a full-health player, score 0, wave 1, and three new zombies.

## Phase 5 — Play check

Run `./build/zombie_rush`:

1. Enter starts wave 1.
2. Move in every direction, aim, and fire.
3. Kill one zombie. The score increases by 10 once.
4. Touch a zombie. Health drops, then the cooldown holds.
5. Die and press Enter. Health, score, wave, bullets, and zombies reset.
6. Clear all three zombies in wave 1. The wave finishes without a crash.

Leave `player_test` and `zombie_test` building. Sprites, sound, and the full five-wave victory pass stay out of this milestone.
