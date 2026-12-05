# Development Plan — 3-Day Scope

## Day 1 — Setup, independent modules, and first integration

**Priority:** Both developers get a basic Allegro window running, then produce a playable prototype with movement, shooting, and one chasing zombie.

### Milestone 0 — Both computers can build

- [ ] Create one GitHub repo with the agreed structure.
- [ ] Install C++ compiler, CMake, and Allegro 5 on both computers.
- [ ] Build and run an Allegro window from the same repository.
- [ ] Agree on `Vector2`, units, input format, and public method signatures.
- [ ] Each teammate creates their own feature branch.

**Done when:** both can clone, build, and run the same starting program.

### Milestone 1 — Work independently

### Developer A
- [ ] Move player with WASD, constrained to the arena.
- [ ] Aim with mouse and shoot bullets with a cooldown.
- [ ] Update and clean up bullets; detect dummy-target hits.
- [ ] Display player health and support receiving damage.

### Developer B
- [ ] Spawn zombies and have them follow a dummy target.
- [ ] Handle zombie health, death, and removal.
- [ ] Start and complete five waves with increasing enemy counts.
- [ ] Track score; display menu, wave/score HUD, win/lose states.

**Done when:** each module works using simple placeholders. Keep test harnesses minimal; do not build separate full games.

### Milestone 2 — First playable integrated build

- [ ] Combine the player, bullets, and zombies in one arena.
- [ ] Bullet hits damage zombies; zombie contacts damage the player.
- [ ] Award points once per elimination.
- [ ] Wave 1 starts and finishes correctly.
- [ ] Game-over and restart work.

**Done when:** the team can play a complete first wave without crashes.

## Day 2 — Complete the game

### Milestone 3 — Finish game

- [ ] All five waves function and ramp up in difficulty.
- [ ] Victory triggers only after wave 5 is cleared.
- [ ] Score, health, and wave number are readable.
- [ ] Handle repeated shooting, many enemies, and restart cleanly.
- [ ] Run on both computers from a clean build.

**Done when:** a new player can play from the menu to a win or loss.

## Day 3 — Test, package, and optional polish

### Milestone 4 — Optional polish (only after milestone 3)

- [ ] Improve sprites and arena artwork.
- [ ] Add gun sounds, hit flash, or simple animation.
- [ ] Balance wave difficulty and improve instructions.
- [ ] Prepare a brief demo and document AI usage.

## Smoke test after every major merge

1. Launch and start game.
2. Move in all directions; aim and fire.
3. Kill a zombie; verify score increments exactly once.
4. Touch a zombie; verify player takes controlled damage.
5. Clear a wave; verify next wave starts.
6. Lose and restart; verify all state resets.
7. Finish wave 5; verify victory.

## Scope guard

If time gets tight, use circles and rectangles instead of sprites and sound. **A complete five-wave game with basic visuals is better than a beautiful unfinished game.**
