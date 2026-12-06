---
name: Player movement and shooting
overview: Build Developer A's milestone 1 on feature/player-combat as a standalone player_test scene with WASD movement, mouse aim, cooldown shooting, dummy-target hits, and health with a damage cooldown.
todos:
  - id: phase-1-move
    content: "Phase 1: Player movement inside the arena, primitives drawing, and the player_test target"
    status: completed
  - id: phase-2-aim
    content: "Phase 2: Mouse aim line from the player toward the cursor"
    status: completed
  - id: phase-3-bullets
    content: "Phase 3: Click-to-shoot bullets with cooldown, lifetime, and cleanup"
    status: completed
  - id: phase-4-dummy
    content: "Phase 4: Circle hits against one stationary dummy target"
    status: completed
  - id: phase-5-health
    content: "Phase 5: Health bar, takeDamage, and the invulnerability cooldown"
    status: completed
  - id: phase-6-pr
    content: "Phase 6: Run the manual player_test checklist and open the pull request"
    status: pending
isProject: false
---

# Player movement, aiming, shooting, and health

Developer A, branch `feature/player-combat`. Milestone 1 from `docs/DEVELOPMENT_PLAN.md` and `docs/TEAM_RESPONSIBILITIES.md`: a test scene with a moving player that shoots a dummy target and can receive test damage.

`src/main.cpp` only opens a 1000×700 window on a 60 Hz timer. `src/player/` is empty. Leave `src/main.cpp` as the shared window. Build the harness as a second target, `player_test`, from `tests/player_scene.cpp`.

## Decisions for milestone 1

Mention these in the pull request. `include/` and `CMakeLists.txt` are shared.

- The test loop reads Allegro keyboard and mouse state, fills a plain `InputState` (`WASD`, fire, mouse position), and passes it to `Player::update`. `Player` and `Bullet` do not poll Allegro events.
- Keep `Player`, `Bullet`, and `InputState` in `src/player/`. `include/Vector2.h` and `include/GameConfig.h` stay the shared types.
- The test scene owns `std::vector<Bullet>`. On integration, `src/game/` takes that collection.
- Store bullets by value. Erase inactive bullets after the update pass.

Playtest values, easy to change later:

- Player speed 220 px/s, radius 16, health 100, damage cooldown 0.5 s
- Bullet speed 480 px/s, radius 4, damage 10, fire cooldown 0.25 s, lifetime 1.5 s

Add a `Config` constant only when the value is part of the shared contract. Positions are pixels. `dt` is seconds.

## Files

- `src/player/InputState.h`
- `src/player/Player.h`, `src/player/Player.cpp`
- `src/player/Bullet.h`, `src/player/Bullet.cpp`
- `tests/player_scene.cpp`
- `CMakeLists.txt` — add the `player_test` target and link `allegro_primitives-5`

Public methods stay compatible with `docs/ARCHITECTURE.md`: `Player::update`, `getPosition`, `getRadius`, `getHealth`, `takeDamage`; `Bullet::update`, `getPosition`, `getRadius`, `getDamage`, `isActive`.

```mermaid
flowchart LR
  Loop[player_test loop] --> Input[InputState]
  Input --> Player[Player update]
  Player --> Bullets[vector of Bullet]
  Bullets --> Dummy[stationary dummy]
  Loop --> DamageKey[test damage key]
  DamageKey --> Player
```

## Phase 1 — Move inside the arena

`Player::update(float dt, const InputState& input)`, `getPosition()`, and `getRadius()`.

WASD moves with `dt`. When two keys are held, normalize the direction so diagonal speed matches cardinal speed. Clamp the center so the circle stays inside 1000×700, using the radius as the margin. Draw the player with Allegro primitives.

**Done when:** the circle moves in all four directions, stops at every edge, and diagonal movement is no faster than straight movement.

## Phase 2 — Aim

Install the mouse in the test loop and store its position in `InputState`. Draw a short line from the player toward the mouse. If the mouse sits on the player, keep the last aim direction.

**Done when:** the line follows the cursor and stays visible at the screen edges.

## Phase 3 — Shoot and update bullets

`Bullet` uses the architecture methods. On left click, if the cooldown has elapsed, the scene appends one bullet. Velocity is the aim direction from the moment of the click. `update` moves it with `dt` and deactivates it when its lifetime ends or its center leaves the arena. Erase inactive bullets after the pass.

**Done when:** clicks fire at a steady cadence, holding the button does not bypass the cooldown, bullets travel straight, and they disappear off-screen and after the lifetime.

## Phase 4 — Hit a dummy target

Draw one stationary circle in `tests/player_scene.cpp` only. A bullet hits it when the distance between centers is less than the sum of the radii. Deactivate that bullet on a hit. Flash or hide the dummy so the hit is visible. The real `Zombie` type belongs to Developer B.

**Done when:** a shot that overlaps the dummy deactivates, a miss does not, and two bullets overlapping the dummy in one update each deactivate once.

## Phase 5 — Health and damage cooldown

`getHealth()` and `takeDamage(int amount)`. Health starts at 100 and never goes below 0. After a hit, further damage is ignored for 0.5 seconds. Tick that cooldown inside `update`. Draw a rectangle health bar with primitives. A test key in the harness calls `takeDamage(10)`.

**Done when:** the bar drops by 10 on each test-key press, holding the key does not drain all health in one second, and health stops at 0.

## Phase 6 — Check and pull request

Run `./build/player_test` and check:

1. Move in every direction and along the edges.
2. Aim at the dummy and fire.
3. Confirm the cooldown and that bullets are removed.
4. Hit the dummy and confirm the bullet dies on contact.
5. Apply test damage and confirm the cooldown and the health bar.

The pull request lists any new `Config` constants and the public `Player` and `Bullet` methods. Sprites, animation, sound, zombie spawning, score, and the game-over screen stay off this branch. Restart and real zombie contact belong to the later `src/game/` integration.
