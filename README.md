# Zombie Rush

**Team size:** Two developers  
**Course project:** 2D zombie survival game in C++ using Allegro 5

## Project description

Zombie Rush is a top-down 2D arcade game. The player moves around an arena, aims and shoots at approaching zombies, and earns points for eliminating them. Zombies chase the player and reduce the player's health on contact. The goal is to survive **five increasingly difficult waves**. The player wins after completing wave 5 and loses if health reaches zero.

## Minimum playable version (must-have)

- [ ] Game window and arena
- [ ] WASD player movement and mouse aiming
- [ ] Click-to-shoot bullets with a short cooldown
- [ ] Zombies spawn and move toward the player
- [ ] Bullets damage/eliminate zombies; zombies damage the player
- [ ] Health bar and score display
- [ ] Five waves with increasing zombie counts
- [ ] Start, game-over, and victory screens

**Out of scope for the first version:** multiplayer, inventory, multiple weapons, complex pathfinding, online accounts, and procedural maps. Sound, sprites, animations, and extra enemy types are optional polish.

## Stack

- **Language:** C++17
- **Library:** Allegro 5 (graphics, input, timer, optional audio)
- **Build:** CMake
- **Collaboration:** Git and GitHub
- **Assets:** Simple shapes first; add sprites/fonts/sounds later

## Core gameplay loop

1. Read keyboard and mouse input.
2. Update player, bullets, and zombies using `deltaTime`.
3. Resolve collisions and apply damage.
4. Remove defeated zombies and award points.
5. Start the next wave when the current wave is cleared.
6. Draw the arena, objects, and UI; check win/loss conditions.

## Suggested defaults (change together if necessary)

| Setting | Initial value |
|---|---|
| Window | 1000 × 700 |
| Target update rate | 60 updates/sec |
| Player movement | WASD |
| Aim/shoot | Mouse aim + left click |
| Health | 100 |
| Waves | 5 |
| Zombie count per wave | 3, 5, 7, 10, 15 |
| Points per elimination | 10 |

These values are starting points for playtesting, not hard requirements.

## Documentation

- [docs/TEAM_RESPONSIBILITIES.md](docs/TEAM_RESPONSIBILITIES.md) — ownership and handoffs
- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) — shared interfaces and integration contract
- [docs/DEVELOPMENT_PLAN.md](docs/DEVELOPMENT_PLAN.md) — milestones and definition of done
- [docs/SETUP_AND_WORKFLOW.md](docs/SETUP_AND_WORKFLOW.md) — repository setup and Git practices

## AI use

AI tools may be used to explain Allegro, debug problems, and review code. Keep a record of significant prompts and what was accepted or modified in [docs/AI_USAGE_LOG.md](docs/AI_USAGE_LOG.md) for the course disclosure.
